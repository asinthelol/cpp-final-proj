'use client';

import { useRef, useMemo, useEffect } from 'react';
import { useFrame } from '@react-three/fiber';
import * as THREE from 'three';
import { DyeShader } from '../shaders/DyeShader';
import type { FluidModule } from '../types/wasm';

interface DyePlaneProps {
  module: FluidModule;
  runSimulation: boolean;
  // Called once per rendered frame (used for the FPS counter)
  onFrame?: () => void;
}

export function DyePlane({ module, runSimulation, onFrame }: DyePlaneProps) {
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

  // Cleanup textures on unmount
  useEffect(() => {
    return () => {
      textures.dyeR.dispose();
      textures.dyeG.dispose();
      textures.dyeB.dispose();
    };
  }, [textures]);

  // Copy one dye grid out of WASM memory into a texture
  const copyDye = (texture: THREE.DataTexture, ptr: number) => {
    // ptr is in bytes, HEAPF32 is indexed by float (4 bytes)
    const offset = ptr / 4;
    (texture.image.data as Float32Array).set(module.HEAPF32.subarray(offset, offset + gridSize));
    texture.needsUpdate = true;
  };

  // Animation loop. update simulation and textures
  useFrame(() => {
    onFrame?.();
    if (!runSimulation) return;

    // Run one simulation step
    module.step();

    copyDye(textures.dyeR, module.getDyeRPtr());
    copyDye(textures.dyeG, module.getDyeGPtr());
    copyDye(textures.dyeB, module.getDyeBPtr());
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
