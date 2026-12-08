'use client';

import { useState } from 'react';
import styles from './Controls.module.scss';

interface ControlsProps {
  isColorful: boolean;
  onColorfulChange: (value: boolean) => void;
  brushSize: number;
  onBrushSizeChange: (value: number) => void;
  dyeAmount: number;
  onDyeAmountChange: (value: number) => void;
  onClear: () => void;
  fps?: number;
}

export function Controls({
  isColorful,
  onColorfulChange,
  brushSize,
  onBrushSizeChange,
  dyeAmount,
  onDyeAmountChange,
  onClear,
  fps,
}: ControlsProps) {
  const [isOpen, setIsOpen] = useState(false);

  return (
    <div className={styles.controls}>
      {/* Mobile Toggle Button */}
      <div 
        className={styles.mobileToggle}
        onClick={() => setIsOpen(!isOpen)}
      >
        <span className={styles.toggleLabel}>
          Controls
          {fps !== undefined && (
            <span className={styles.fpsInline}> • {Math.round(fps)} FPS</span>
          )}
        </span>
        <span className={`${styles.toggleIcon} ${isOpen ? styles.open : ''}`}>
          ▼
        </span>
      </div>

      {/* Content */}
      <div className={`${styles.content} ${isOpen ? styles.open : ''}`}>
        <div className={styles.controlsPanel}>
          <h2>
            Fluid Simulation
            {fps !== undefined && (
              <span className={styles.fpsCounter}>{Math.round(fps)} FPS</span>
            )}
          </h2>

          {/* Colorful Mode Toggle */}
          <div className={styles.controlGroup}>
            <label>
              <input
                type="checkbox"
                checked={isColorful}
                onChange={(e) => onColorfulChange(e.target.checked)}
              />
              <span>Colorful Mode</span>
            </label>
          </div>

          {/* Brush Size Slider */}
          <div className={styles.controlGroup}>
            <label>
              <span>Brush Size: {brushSize}</span>
              <input
                type="range"
                min="1"
                max="10"
                step="1"
                value={brushSize}
                onChange={(e) => onBrushSizeChange(Number(e.target.value))}
              />
            </label>
          </div>

          {/* Dye Amount Slider */}
          <div className={styles.controlGroup}>
            <label>
              <span>Dye Amount: {dyeAmount.toFixed(1)}</span>
              <input
                type="range"
                min="0.1"
                max="1.0"
                step="0.1"
                value={dyeAmount}
                onChange={(e) => onDyeAmountChange(Number(e.target.value))}
              />
            </label>
          </div>

          {/* Clear Button */}
          <div className={styles.controlGroup}>
            <button onClick={onClear} className={styles.clearButton}>
              Clear Simulation
            </button>
          </div>

          {/* Instructions */}
          <div className={styles.instructions}>
            <p><strong>Click and drag</strong> to paint fluid</p>
            <p>Faster motion = stronger flow</p>
          </div>
        </div>
      </div>
    </div>
  );
}
