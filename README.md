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

## How To Use

1. Click and drag on the screen to paint fluid.
2. Move faster to push the fluid harder.
3. Open the controls panel to change the brush size, the amount of dye, or turn on Colorful Mode.
4. Click "Clear Simulation" to start over.

## How It Works

The screen is a 512 × 512 grid. Every cell stores a velocity (`u` sideways, `v` up/down), a pressure and an amount of red, green and blue dye. Each frame runs one step of the simulation in [simulation.cpp](src/cpp/simulation/simulation.cpp), in this order:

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

### Painting

When you drag, [injection.cpp](src/cpp/utils/injection.cpp) adds velocity and dye in a circle around the cursor:

- Velocity uses a **Gaussian brush** (smooth falloff), so pushes blend in without hard edges.
- Dye uses a **linear brush** (fades evenly to the edge of the radius) and is capped at 1.0 per channel.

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

### Rendering

1. [useFluidSimulation.ts](src/hooks/useFluidSimulation.ts) loads `public/wasm/fluid_physics.js` and the `.wasm` file next to it.
2. Every frame, [DyePlane.tsx](src/components/DyePlane.tsx) calls `step()`, then copies the three dye grids straight out of WebAssembly memory into three float textures.
3. A shader ([DyeShader.ts](src/shaders/DyeShader.ts)) combines them into the colors on screen on a fullscreen quad.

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
