#ifndef CONFIG_H
#define CONFIG_H

/* Stores all simulation settings.
 * Each cell in your simulation represents
 * a point where calculations need to happen.
 * Increasing the grid dimensions means more
 * calculations for the computer to process
 * every frame.
 * 
 * In other words, we are trying to balance
 * visual detail and performance.
 */
struct SimConfig {
    // Grid
    int   width  = 256;   // Grid width
    int   height = 256;   // Grid height
    float dx     = 1.0f;  // Cell size
    float dt     = 0.01f; // Time step

    // Physics settings
    float viscosity         = 0.00001f; // Thickness of the fluid (low = water)
    float vorticityStrength = 2.0f;     // Strength of swirls
    float dyeDissipation    = 0.98f;    // Amount of dye remaining each step

    // Solver accuracy (more = slower but more accurate)
    int diffusionIterations = 3;  // Number of diffusion steps
    int pressureIterations  = 10; // Number of pressure steps

    // Checks that all settings are valid.
    void validate() const;
};

#endif // CONFIG_H
