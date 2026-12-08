// Color utility functions for fluid simulation

/**
 * Convert HSL color to RGB
 * @param h Hue (0-360)
 * @param s Saturation (0-1)
 * @param l Lightness (0-1)
 * @returns [r, g, b] each 0-1
 */
export function hslToRgb(h: number, s: number, l: number): [number, number, number] {
  h = h / 360;
  
  const hue2rgb = (p: number, q: number, t: number) => {
    if (t < 0) t += 1;
    if (t > 1) t -= 1;
    if (t < 1/6) return p + (q - p) * 6 * t;
    if (t < 1/2) return q;
    if (t < 2/3) return p + (q - p) * (2/3 - t) * 6;
    return p;
  };

  if (s === 0) {
    return [l, l, l]; // grey
  }

  const q = l < 0.5 ? l * (1 + s) : l + s - l * s;
  const p = 2 * l - q;
  
  const r = hue2rgb(p, q, h + 1/3);
  const g = hue2rgb(p, q, h);
  const b = hue2rgb(p, q, h - 1/3);

  return [r, g, b];
}

// Neon color palette (30 vibrant procreate colors)
const NEON_PALETTE: [number, number, number][] = [
  // Row 1 - Blues/Cyans
  [0.27, 0.0, 1.0],   // Electric Purple-Blue
  [0.0, 0.27, 1.0],   // Electric Blue
  [0.0, 0.75, 1.0],   // Bright Cyan
  [0.0, 0.9, 1.0],    // Light Cyan
  [0.0, 1.0, 0.75],   // Cyan-Green
  [0.4, 1.0, 0.5],    // Mint Green
  
  // Row 2 - Yellows/Reds/Oranges
  [0.75, 1.0, 0.0],   // Neon Yellow-Green
  [1.0, 0.75, 0.0],   // Golden Yellow
  [1.0, 1.0, 0.0],    // Pure Yellow
  [1.0, 0.9, 0.0],    // Bright Yellow
  [1.0, 0.0, 0.0],    // Pure Red
  [1.0, 0.4, 0.0],    // Bright Orange
  
  // Row 3 - Dark Greens/Oranges
  [0.0, 0.4, 0.0],    // Dark Green
  [0.2, 0.5, 0.0],    // Dark Yellow-Green
  [1.0, 0.6, 0.0],    // Orange
  [1.0, 0.5, 0.0],    // Deep Orange
  [1.0, 0.55, 0.2],   // Peach Orange
  [1.0, 0.5, 0.1],    // Vibrant Orange
  
  // Row 4 - Dark Greens/Dark Reds/Purples
  [0.0, 0.5, 0.1],    // Dark Forest Green
  [0.1, 0.6, 0.2],    // Dark Seafoam Green
  [0.3, 0.5, 0.2],    // Muted Green
  [0.5, 0.0, 0.0],    // Dark Red
  [0.6, 0.0, 0.1],    // Deep Crimson
  [0.9, 0.5, 1.0],    // Light Purple
  
  // Row 5 - Cyans/Purples
  [0.0, 0.9, 1.0],    // Sky Blue
  [0.6, 0.8, 1.0],    // Pale Blue
  [0.75, 0.75, 1.0],  // Lavender
  [0.5, 0.0, 1.0],    // Electric Purple
  [0.6, 0.0, 0.8],    // Deep Purple
  [0.7, 0.3, 1.0],    // Light Purple-Pink
];

/**
 * Generate a random neon color from the palette
 * @returns [r, g, b] each 0-1
 */
export function getRandomVibrantColor(): [number, number, number] {
  const index = Math.floor(Math.random() * NEON_PALETTE.length);
  return NEON_PALETTE[index];
}

/**
 * Get white color
 * @returns [1, 1, 1]
 */
export function getWhiteColor(): [number, number, number] {
  return [1.0, 1.0, 1.0];
}
