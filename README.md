# Fluid Simulation – Paint with Smoke!

A real-time 2D fluid simulation that runs in the browser. The physics is written in C++, compiled to WebAssembly, and drawn with Three.js inside a Next.js app.

## Quick Start

Requires Node.js and Git. Emscripten (the C++ to WebAssembly compiler) is installed for you if you don't already have it.

1. Clone the repo

```bash
git clone https://github.com/asinthelol/cpp-final-proj.git
cd cpp-final-proj
```

2. Install the dependencies

```bash
npm install
```

This also downloads Emscripten into `emsdk/` (if `emcc` isn't on your PATH) and compiles the C++ into `public/wasm/`.

3. Start the app

```bash
npm run dev
```

Navigate to http://localhost:3000/

### Rebuilding the C++

After changing anything in `src/cpp/`, recompile it:

```bash
npm run compile:wasm
```

This runs `scripts/build-wasm.bat` on Windows and `scripts/build-wasm.sh` everywhere else. Both look for Emscripten on your PATH, then in `./emsdk`, `../emsdk` and `~/emsdk`.

> **Note:** If the build says Emscripten isn't found, run `npm run setup:emscripten`, then activate it in your terminal with `.\emsdk\emsdk_env.bat` (Windows) or `source ./emsdk/emsdk_env.sh` (macOS/Linux).

`npm run build` compiles the WebAssembly and then builds the site for production.

### Running the C++ on its own

The physics also builds as a normal program, no browser needed. It runs 1000 steps and prints its progress. On Linux, macOS or WSL:

```bash
bash SETUP_ONCE.sh   # installs g++ and make if you don't have them
make exe
./bin/main
```

`make clean` deletes the build files.

## How To Use

1. Click and drag on the screen to paint fluid.
2. Move faster to push the fluid harder.
3. Open the controls panel to change the brush size, the amount of dye, or turn on Colorful Mode.
4. Click "Clear Simulation" to start over.

## How It Works

The screen is a 512 × 512 grid. The C++ runs the physics on that grid, and the browser handles input and drawing. They talk through a few functions exported from [wasm_bindings.cpp](src/cpp/bindings/wasm_bindings.cpp) (`init`, `step`, `injectFluid`, `reset` and the dye pointers).

### The Grids

Everything the simulation knows lives in [state.cpp](src/cpp/core/state.cpp) as 13 grids of floats, one value per cell:

- `u`, `v`: velocity (`u` sideways, `v` up/down)
- `pressure`, `divergence`, `vorticity`: worked out fresh every step
- `dye_r`, `dye_g`, `dye_b`: how much of each color is in the cell (0 to 1)
- `u_temp`, `v_temp`, `dye_*_temp`: scratch space, so a step can read the old values while it writes new ones

### Loading

1. [useFluidSimulation.ts](src/hooks/useFluidSimulation.ts) fetches `public/wasm/fluid_physics.js`, which loads `fluid_physics.wasm` next to it.
2. `init()` sets every grid to zero.
3. While this happens the page shows "Loading simulation..."; if it fails, it shows the error instead.

### Each Frame

[DyePlane.tsx](src/components/DyePlane.tsx) runs this once per screen refresh:

1. `step()` moves the physics forward by one time step (below).
2. The three dye grids are copied straight out of WebAssembly memory into three textures. The C++ hands back a pointer to each grid, and JavaScript reads that memory directly, so nothing gets converted.
3. The shader draws the textures on a quad that fills the screen.
4. The FPS counter adds one to its count.

> **Note:** `DT` is the same every step, and there is one step per frame, so the fluid moves faster on a 120 Hz screen than a 60 Hz one.

### Painting

1. [useMouseInput.ts](src/hooks/useMouseInput.ts) listens for pointer events, so mouse, touch and pen all work. On every move it works out the pointer's speed: distance moved / time since the last move.
2. Pressing down picks the stroke's color: white, or a random one from a 30-color neon palette ([colors.ts](src/utils/colors.ts)) in Colorful Mode. It stays the same until you let go.
3. While you drag, [FluidSimulation.tsx](src/components/FluidSimulation.tsx), at most once every 16 ms:
   - turns the screen position into a grid cell, flipping Y because the screen counts down from the top and the grid counts up from the bottom,
   - scales the pointer speed by 0.05 to get the push,
   - scales the brush slider to the grid (`slider × 512 / 128`, so the default 2 becomes a radius of 8 cells),
   - calls `injectFluid` with all of that.
4. In C++, [injection.cpp](src/cpp/utils/injection.cpp) adds velocity and dye in a circle around that cell:
   - Velocity uses a **Gaussian brush** (smooth falloff), so pushes blend in without hard edges.
   - Dye uses a **linear brush** (fades evenly to the edge of the radius) and is capped at 1.0 per channel.

"Clear Simulation" calls `reset()`, which is the same as `init()`.

### The Physics Step

[simulation.cpp](src/cpp/simulation/simulation.cpp) runs these in order:

1. **Vorticity confinement** ([vorticity.cpp](src/cpp/physics/vorticity.cpp)): the simulation loses small swirls over time because of rounding on the grid. This step measures how much each cell is spinning, finds the direction toward stronger spin, and pushes sideways to it. That keeps the curls and tendrils alive.
2. **Diffusion** ([diffusion.cpp](src/cpp/physics/diffusion.cpp)): viscosity, or how "thick" the fluid is. Each cell's velocity is blended with its four neighbors (3 Jacobi iterations). The fluid is set up to act like water, which is so thin that this blur is too small to see, so the step is skipped unless `VISCOSITY` is raised.
3. **Advection** ([advection.cpp](src/cpp/physics/advection.cpp)): the fluid carries its own velocity along. Instead of pushing values forward, each cell looks *backward* along its velocity to find where its fluid came from, and takes the value there, blended from the four nearest cells. This is called semi-Lagrangian advection, and it stays stable even with big time steps.
4. **Pressure projection** ([pressure.cpp](src/cpp/physics/pressure.cpp)): real liquids can't be squished, so fluid going into a cell has to equal fluid coming out. This step:
   - measures the **divergence** (how much each cell is gaining or losing fluid),
   - solves for a **pressure** field that would cancel it (10 Jacobi iterations, each cell becomes the average of its neighbors minus its divergence),
   - subtracts the pressure **gradient** from the velocity, which leaves only the swirling, incompressible part.
5. **Dye advection**: the dye is carried by the new velocity, using the same look-backward trick. One trace is shared by all three color channels.
6. **Dissipation**: the dye is multiplied by 0.98 each step so it slowly fades. Values below 0.0001 are set to zero.

### Edges

[boundary.cpp](src/cpp/utils/boundary.cpp) treats the edges of the grid as solid walls:

- Velocity on the edge is set to zero, so nothing flows out of the screen.
- Pressure on the edge copies its inner neighbor, so the walls don't push on the fluid.

### Drawing the Dye

For every pixel, [DyeShader.ts](src/shaders/DyeShader.ts):

1. reads red, green and blue from the three textures (linear filtering smooths the 512 × 512 grid up to your screen size),
2. brightens each one with `pow(x × 2.5, 0.8)`, so faint dye still glows,
3. adds a bit of **bloom** based on the average brightness,
4. sets the transparency from the strongest color, so empty cells show the black background.

### Settings

All of the physics constants are in [config.h](src/cpp/core/config.h):

| Setting | Value | What it does |
| --- | --- | --- |
| `NX`, `NY` | 512 | Grid size |
| `DT` | 0.01 | Time step |
| `VISCOSITY` | 0.00001 | How thick the fluid is |
| `VORTICITY_STRENGTH` | 2.0 | How hard swirls are kept alive |
| `DYE_DISSIPATION` | 0.98 | How quickly dye fades |
| `MIN_DIFFUSION` | 0.0001 | Below this, diffusion is skipped |

Recompile with `npm run compile:wasm` after changing them.

### Notes

- Each grid is a `Field` ([field.h](src/cpp/core/field.h)). Steps that need a scratch copy write into a second field and then `swap` the two, which trades memory pointers instead of copying 512 × 512 floats.
- Bad brush settings throw a `ConfigError` and that stroke is skipped. A `GridMismatchError` during a step resets the simulation instead of crashing.
- The C++ is built with `-O3`, link-time optimization and WebAssembly SIMD.
- Compiled without Emscripten, [wasm_bindings.cpp](src/cpp/bindings/wasm_bindings.cpp) has a `main()` that runs 1000 steps in the terminal, for testing the physics on its own.

## Features

- Real-time fluid at 512 × 512
- Click and drag to paint
- Colorful Mode
- Adjustable brush size and dye amount
- FPS counter
- Works on mobile

## Built With

- C++
- Emscripten / WebAssembly
- React
- Next.js
- Three.js (React Three Fiber)
- Sass

## License

I don't care what you do with it, just don't say you made this.
