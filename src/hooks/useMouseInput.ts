'use client';

import { useState, useRef, useCallback } from 'react';

interface MouseState {
  x: number;
  y: number;
  prevX: number;
  prevY: number;
  isPressed: boolean;
  velocityX: number;
  velocityY: number;
}

export function useMouseInput() {
  const [mouseState, setMouseState] = useState<MouseState>({
    x: 0,
    y: 0,
    prevX: 0,
    prevY: 0,
    isPressed: false,
    velocityX: 0,
    velocityY: 0,
  });
  
  const lastTimeRef = useRef(0); // set on pointer down

  const handlePointerDown = useCallback((event: React.PointerEvent) => {
    const rect = event.currentTarget.getBoundingClientRect();
    const x = event.clientX - rect.left;
    const y = event.clientY - rect.top;
    
    setMouseState(prev => ({
      ...prev,
      x,
      y,
      prevX: x,
      prevY: y,
      isPressed: true,
      velocityX: 0,
      velocityY: 0,
    }));
    
    lastTimeRef.current = Date.now();
  }, []);

  const handlePointerMove = useCallback((event: React.PointerEvent) => {
    const rect = event.currentTarget.getBoundingClientRect();
    const x = event.clientX - rect.left;
    const y = event.clientY - rect.top;
    
    setMouseState(prev => {
      const now = Date.now();
      const deltaTime = Math.max((now - lastTimeRef.current) / 1000, 0.001); // seconds
      lastTimeRef.current = now;
      
      const dx = x - prev.x;
      const dy = y - prev.y;
      
      return {
        x,
        y,
        prevX: prev.x,
        prevY: prev.y,
        isPressed: prev.isPressed,
        velocityX: dx / deltaTime,
        velocityY: dy / deltaTime,
      };
    });
  }, []);

  const handlePointerUp = useCallback(() => {
    setMouseState(prev => ({
      ...prev,
      isPressed: false,
      velocityX: 0,
      velocityY: 0,
    }));
  }, []);

  // Convert screen coordinates to grid coordinates
  const screenToGrid = useCallback((
    screenX: number,
    screenY: number,
    canvasWidth: number,
    canvasHeight: number,
    gridWidth: number,
    gridHeight: number
  ) => {
    const gridX = Math.floor((screenX / canvasWidth) * gridWidth);
    // screen Y=0 is top, but grid Y=0 is bottom
    const gridY = Math.floor(((canvasHeight - screenY) / canvasHeight) * gridHeight);
    
    return {
      gridX: Math.max(0, Math.min(gridX, gridWidth - 1)),
      gridY: Math.max(0, Math.min(gridY, gridHeight - 1)),
    };
  }, []);

  return {
    mouseState,
    handlers: {
      onPointerDown: handlePointerDown,
      onPointerMove: handlePointerMove,
      onPointerUp: handlePointerUp,
      onPointerLeave: handlePointerUp,
    },
    screenToGrid,
  };
}
