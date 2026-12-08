'use client';

import { useState, useEffect } from 'react';
import type { FluidModule } from '../types/wasm';

export function useFluidSimulation() {
  const [module, setModule] = useState<FluidModule | null>(null);
  const [isLoading, setIsLoading] = useState(true);
  const [error, setError] = useState<Error | null>(null);

  useEffect(() => {
    if (typeof window === 'undefined') {
      return;
    }

    let mounted = true;

    async function loadWASM() {
      try {
        setIsLoading(true);
        
        // Fetch and execute the generated JS file
        const response = await fetch('/wasm/fluid_physics.js');
        if (!response.ok) {
          throw new Error(`Failed to fetch WASM module: ${response.statusText}`);
        }
        
        const jsCode = await response.text();
        
        // Create a function from the code and execute it
        // The code defines createFluidModule function
        const createModuleFunc = new Function(jsCode + '\nreturn createFluidModule;');
        const createFluidModule = createModuleFunc();
        
        if (!createFluidModule) {
          throw new Error('createFluidModule not found in WASM script');
        }
        
        const wasmModule = await createFluidModule({
          locateFile: (path: string) => {
            if (path.endsWith('.wasm')) {
              return '/wasm/' + path;
            }
            return path;
          }
        }) as FluidModule;
        
        if (!mounted) return;
        
        // Initialize the simulation
        wasmModule.init();
        
        setModule(wasmModule);
        setIsLoading(false);
        
        console.log('WASM module loaded successfully');
        console.log(`  Grid size: ${wasmModule.getGridWidth()}x${wasmModule.getGridHeight()}`);
      } catch (err) {
        if (!mounted) return;
        
        const error = err instanceof Error ? err : new Error('Failed to load WASM module');
        setError(error);
        setIsLoading(false);
        console.error('Failed to load WASM module:', error);
      }
    }

    loadWASM();

    return () => {
      mounted = false;
      // WASM module cleanup is handled automatically
    };
  }, []);

  return { module, isLoading, error };
}
