// Functions bound in src/cpp/bindings/wasm_bindings.cpp
export interface FluidModule {
  // Initialize simulation (reset all fields to zero)
  init(): void;
  
  // Run one simulation time step
  step(): void;
  
  // Get memory pointers to dye data
  getDyeRPtr(): number;
  getDyeGPtr(): number;
  getDyeBPtr(): number;
  
  // Get grid dimensions
  getGridWidth(): number;
  getGridHeight(): number;
  getGridSize(): number;
  
  // Bulk copy of dye data to destination buffers (pointers)
  copyDyeToBuffers(rDest: number, gDest: number, bDest: number): void;
  
  // Inject fluid at grid position with velocity and color
  injectFluid(
    gridX: number,
    gridY: number,
    velX: number,
    velY: number,
    r: number,
    g: number,
    b: number,
    radius: number,
    amount: number
  ): void;
  
  // Reset simulation to initial state
  reset(): void;
  
  // WASM memory as floats (exported via EXPORTED_RUNTIME_METHODS in build-wasm)
  HEAPF32: Float32Array;
}

// Options passed when creating the module
export interface FluidModuleOptions {
  locateFile?: (path: string) => string;
}

// Emscripten module factory function
declare function createFluidModule(options?: FluidModuleOptions): Promise<FluidModule>;

export default createFluidModule;

// Extend window to include the WASM module loader
declare global {
  interface Window {
    createFluidModule?: typeof createFluidModule;
  }
}
