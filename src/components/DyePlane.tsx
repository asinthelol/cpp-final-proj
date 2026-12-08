'use client';

import { useRef, useMemo, useEffect } from 'react';
import { useFrame } from '@react-three/fiber';
import * as THREE from 'three';
import { DyeShader } from '../shaders/DyeShader';
import type { FluidModule } from '../types/wasm';

interface DyePlaneProps {
  module: FluidModule;
  runSimulation: boolean;
}

export function DyePlane({ module, runSimulation }: DyePlaneProps) {
  const meshRef = useRef<THREE.Mesh>(null);
  const materialRef = useRef<THREE.ShaderMaterial>(null);
  
  const gridWidth = module.getGridWidth();
  const gridHeight = module.getGridHeight();
  const gridSize = module.getGridSize();

  // Create textures for RGB dye channels
  const textures = useMemo(() => {
    const createTexture = () => {
      const data = new Float32Array(gridSize);
      const texture = new THREE.DataTexture(
        data,
        gridWidth,
        gridHeight,
        THREE.RedFormat,
        THREE.FloatType
      );
      texture.minFilter = THREE.LinearFilter;
      texture.magFilter = THREE.LinearFilter;
      texture.needsUpdate = true;
      return texture;
    };

    return {
      dyeR: createTexture(),
      dyeG: createTexture(),
      dyeB: createTexture(),
    };
  }, [gridWidth, gridHeight, gridSize]);

  // Allocate WASM buffers for fast copy (allocate once, reuse every frame)
  const wasmBuffers = useMemo(() => {
    const bytesPerBuffer = gridSize * 4; // 4 bytes per float
    const _malloc = (module as any)._malloc;
    
    if (!_malloc) {
      console.warn('_malloc not available, will use fallback method');
      return null;
    }
    
    return {
      rPtr: _malloc(bytesPerBuffer),
      gPtr: _malloc(bytesPerBuffer),
      bPtr: _malloc(bytesPerBuffer),
    };
  }, [gridSize, module]);

  // Cleanup textures and WASM buffers on unmount
  useEffect(() => {
    return () => {
      textures.dyeR.dispose();
      textures.dyeG.dispose();
      textures.dyeB.dispose();
      
      // Free WASM memory
      if (wasmBuffers) {
        const _free = (module as any)._free;
        if (_free) {
          _free(wasmBuffers.rPtr);
          _free(wasmBuffers.gPtr);
          _free(wasmBuffers.bPtr);
        }
      }
    };
  }, [textures, wasmBuffers, module]);

  // Animation loop. update simulation and textures
  useFrame(() => {
    if (!runSimulation) return;
    
    // Run one simulation step
    module.step();
    
    // Update texture data
    const dyeRImage = textures.dyeR.image.data as Float32Array;
    const dyeGImage = textures.dyeG.image.data as Float32Array;
    const dyeBImage = textures.dyeB.image.data as Float32Array;
    
    // Try HEAPF32 access first
    const heapF32 = (module as any).HEAPF32;
    
    if (heapF32) {
      // Direct memory view
      const dyeRPtr = module.getDyeRPtr();
      const dyeGPtr = module.getDyeGPtr();
      const dyeBPtr = module.getDyeBPtr();
      
      const dyeROffset = dyeRPtr / 4;
      const dyeGOffset = dyeGPtr / 4;
      const dyeBOffset = dyeBPtr / 4;
      
      dyeRImage.set(heapF32.subarray(dyeROffset, dyeROffset + gridSize));
      dyeGImage.set(heapF32.subarray(dyeGOffset, dyeGOffset + gridSize));
      dyeBImage.set(heapF32.subarray(dyeBOffset, dyeBOffset + gridSize));
    } else {
      // Fallback to getValue (slower)
      const getValue = (module as any).getValue;
      if (!getValue) {
        console.error('No memory access method available');
        return;
      }
      
      const dyeRPtr = module.getDyeRPtr();
      const dyeGPtr = module.getDyeGPtr();
      const dyeBPtr = module.getDyeBPtr();
      
      for (let i = 0; i < gridSize; i++) {
        const offset = i * 4;
        dyeRImage[i] = getValue(dyeRPtr + offset, 'float');
        dyeGImage[i] = getValue(dyeGPtr + offset, 'float');
        dyeBImage[i] = getValue(dyeBPtr + offset, 'float');
      }
    }
    
    textures.dyeR.needsUpdate = true;
    textures.dyeG.needsUpdate = true;
    textures.dyeB.needsUpdate = true;
  });

  return (
    <mesh ref={meshRef}>
      {/* Fullscreen quad */}
      <planeGeometry args={[2, 2]} />
      
      {/* Custom shader material */}
      <shaderMaterial
        ref={materialRef}
        vertexShader={DyeShader.vertexShader}
        fragmentShader={DyeShader.fragmentShader}
        uniforms={{
          dyeR: { value: textures.dyeR },
          dyeG: { value: textures.dyeG },
          dyeB: { value: textures.dyeB },
        }}
        transparent
        depthWrite={false}
        blending={THREE.AdditiveBlending}
      />
    </mesh>
  );
}
