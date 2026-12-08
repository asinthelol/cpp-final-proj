'use client';

import { useState, useRef, useCallback } from 'react';
import { useFluidSimulation } from '../hooks/useFluidSimulation';
import { useMouseInput } from '../hooks/useMouseInput';
import { FluidScene } from './FluidScene';
import { Controls } from './Controls';
import { getRandomVibrantColor, getWhiteColor } from '../utils/colors';
import styles from './FluidSimulation.module.scss';

export function FluidSimulation() {
  const { module, isLoading, error } = useFluidSimulation();
  const { mouseState, handlers, screenToGrid } = useMouseInput();
  
  const [isColorful, setIsColorful] = useState(false);
  const [brushSize, setBrushSize] = useState(2);
  const [dyeAmount, setDyeAmount] = useState(0.4);
  const [runSimulation] = useState(true);
  const [fps, setFps] = useState(0);
  const [currentColor, setCurrentColor] = useState<[number, number, number]>(getWhiteColor());
  
  const containerRef = useRef<HTMLDivElement>(null);
  const fpsTimeRef = useRef(0); // set on first update
  const fpsCountRef = useRef(0);
  const lastInjectionTimeRef = useRef(0);
  const injectionIntervalMs = 16; // Inject every ~16ms (60fps)

  // Update FPS counter
  const updateFPS = useCallback(() => {
    fpsCountRef.current++;
    const now = Date.now();
    if (fpsTimeRef.current === 0) fpsTimeRef.current = now;
    const elapsed = now - fpsTimeRef.current;
    
    if (elapsed >= 1000) {
      setFps((fpsCountRef.current * 1000) / elapsed);
      fpsCountRef.current = 0;
      fpsTimeRef.current = now;
    }
  }, []);

  // Pick a new color every mouse down
  const handlePointerDown = useCallback((event: React.PointerEvent) => {
    handlers.onPointerDown(event);
    
    if (isColorful) {
      setCurrentColor(getRandomVibrantColor());
    } else {
      setCurrentColor(getWhiteColor());
    }
    
    // Reset injection timer on new click
    lastInjectionTimeRef.current = 0;
  }, [handlers, isColorful]);

  // Handle mouse injection
  const handlePointerMove = useCallback((event: React.PointerEvent) => {
    handlers.onPointerMove(event);

    if (!module || !mouseState.isPressed) return;
    
    // Time-based injection for consistent dye flow
    const now = Date.now();
    if (now - lastInjectionTimeRef.current < injectionIntervalMs) {
      return; // Skip injection if not enough time has passed
    }
    lastInjectionTimeRef.current = now;
    
    // Use the event target's bounding rect
    // This should match what useMouseInput is using
    const rect = (event.currentTarget as HTMLElement).getBoundingClientRect();
    const { gridX, gridY } = screenToGrid(
      mouseState.x,
      mouseState.y,
      rect.width,
      rect.height,
      module.getGridWidth(),
      module.getGridHeight()
    );
    
    // Use the current color (set on mouse down)
    const color = currentColor;
    
    // Scale velocity
    const velocityScale = 0.05;
    const velX = mouseState.velocityX * velocityScale;
    // Negate Y velocity because screen Y increases downward but grid Y increases upward
    const velY = -mouseState.velocityY * velocityScale;
    
    // Scale brush size relative to grid size (base size for 128x128 grid)
    const gridWidth = module.getGridWidth();
    const scaledBrushSize = Math.round(brushSize * (gridWidth / 128));
    
    // Inject fluid at cursor position
    module.injectFluid(
      gridX,
      gridY,
      velX,
      velY,
      color[0],
      color[1],
      color[2],
      scaledBrushSize,
      dyeAmount
    );
  }, [module, mouseState, handlers, screenToGrid, currentColor, brushSize, dyeAmount, injectionIntervalMs]);

  const handleClear = useCallback(() => {
    if (module) {
      module.reset();
    }
  }, [module]);

  if (isLoading) {
    return (
      <div className={styles.loadingContainer}>
        <div>
          <div className={styles.loadingTitle}>Loading simulation...</div>
          <div className={styles.loadingSubtitle}>Initializing WebAssembly module</div>
        </div>
      </div>
    );
  }

  if (error) {
    return (
      <div className={styles.errorContainer}>
        <div>
          <div className={styles.errorTitle}>Failed to load simulation</div>
          <div className={styles.errorMessage}>{error.message}</div>
        </div>
      </div>
    );
  }

  if (!module) return null;

  return (
    <div 
      ref={containerRef}
      className={styles.container}
    >
      <FluidScene
        module={module}
        runSimulation={runSimulation}
        onFrame={updateFPS}
        onPointerDown={handlePointerDown}
        onPointerMove={handlePointerMove}
        onPointerUp={handlers.onPointerUp}
        onPointerLeave={handlers.onPointerLeave}
      />
      
      <Controls
        isColorful={isColorful}
        onColorfulChange={setIsColorful}
        brushSize={brushSize}
        onBrushSizeChange={setBrushSize}
        dyeAmount={dyeAmount}
        onDyeAmountChange={setDyeAmount}
        onClear={handleClear}
        fps={fps}
      />
    </div>
  );
}
