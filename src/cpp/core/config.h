#ifndef CONFIG_H
#define CONFIG_H

// === Grid Configuration ===
const int NX{512};              // Grid width (number of cells in x-direction)
const int NY{512};              // Grid height (number of cells in y-direction)
const float DX{1.0f};           // Grid cell size (spatial resolution)
const float DT{0.01f};          // Time step size (temporal resolution)

// === Physics Parameters ===
const float VISCOSITY{0.00001f};        // Fluid viscosity (0.00001 = very low, like water)
const float DENSITY{1.0f};              // Fluid density (normalized to 1.0)
const float VORTICITY_STRENGTH{2.0f};   // Vorticity confinement strength (2.0 = strong turbulence, creates flame-like tendrils)
const float DYE_DISSIPATION{0.98f};     // Dye fade rate per frame (0.98 = slow fade)
const float MIN_DIFFUSION{1e-4f};       // Skip diffusion when VISCOSITY * DT / DX² is below this (too small to see)

// === Helper Functions ===

// Turn 2D grid indices into 1D array index
// Converts (i,j) grid coordinates to linear memory index
inline int idx(int i, int j) {
    return j * NX + i;
}

#endif // CONFIG_H
