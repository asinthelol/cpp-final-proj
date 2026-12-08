'use client';

import { Canvas } from '@react-three/fiber';
import { DyePlane } from './DyePlane';
import type { FluidModule } from '../types/wasm';

interface FluidSceneProps {
  module: FluidModule;
  runSimulation: boolean;
  onFrame?: () => void;
  onPointerDown: (event: React.PointerEvent) => void;
  onPointerMove: (event: React.PointerEvent) => void;
  onPointerUp: (event: React.PointerEvent) => void;
  onPointerLeave: (event: React.PointerEvent) => void;
}

export function FluidScene({
  module,
  runSimulation,
  onFrame,
  onPointerDown,
  onPointerMove,
  onPointerUp,
  onPointerLeave,
}: FluidSceneProps) {
  return (
    <div style={{ width: '100%', height: '100%', background: '#000' }}>
      <Canvas
        orthographic
        camera={{ 
          position: [0, 0, 1], 
          zoom: 1,
          near: 0.1,
          far: 1000,
          left: -1,
          right: 1,
          top: 1,
          bottom: -1
        }}
        gl={{ 
          alpha: false, 
          antialias: false,
          powerPreference: 'high-performance',
          precision: 'lowp',
        }}
        dpr={1}
        frameloop="always"
        onPointerDown={onPointerDown}
        onPointerMove={onPointerMove}
        onPointerUp={onPointerUp}
        onPointerLeave={onPointerLeave}
      >
        <DyePlane module={module} runSimulation={runSimulation} onFrame={onFrame} />
      </Canvas>
    </div>
  );
}
