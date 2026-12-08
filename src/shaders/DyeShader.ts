// Custom shader for rendering fluid dye

export const DyeShader = {
  vertexShader: `
    varying vec2 vUv;
    
    void main() {
      vUv = uv;
      gl_Position = projectionMatrix * modelViewMatrix * vec4(position, 1.0);
    }
  `,
  
  fragmentShader: `
    uniform sampler2D dyeR;
    uniform sampler2D dyeG;
    uniform sampler2D dyeB;
    
    varying vec2 vUv;
    
    void main() {
      // Sample each color channel from separate textures
      float r = texture2D(dyeR, vUv).r;
      float g = texture2D(dyeG, vUv).r;
      float b = texture2D(dyeB, vUv).r;
      
      // Apply power curve to create glow effect. makes dim areas brighter
      r = pow(r * 2.5, 0.8);
      g = pow(g * 2.5, 0.8);
      b = pow(b * 2.5, 0.8);
      
      // Add bloom by expanding the bright areas
      float brightness = (r + g + b) / 3.0;
      float bloom = pow(brightness, 0.5) * 0.3;
      r = r + bloom;
      g = g + bloom;
      b = b + bloom;
      
      // Calculate alpha with softer falloff
      float density = max(max(r, g), b);
      float alpha = pow(min(density, 1.0), 0.7);
      
      // Output color with enhanced brightness
      gl_FragColor = vec4(r, g, b, alpha);
    }
  `,
};
