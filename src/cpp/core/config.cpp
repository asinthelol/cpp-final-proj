#include "core/config.h"
#include "core/errors.h"

// Smallest grid that still has room inside the walls.
const int MIN_GRID_SIZE = 8;

void SimConfig::validate() const {
    if (width < MIN_GRID_SIZE || height < MIN_GRID_SIZE) {
        throw ConfigError("Grid must be at least 8x8.");
    }
    if (dx <= 0.0f) {
        throw ConfigError("Cell size (dx) must be positive.");
    }
    if (dt <= 0.0f) {
        throw ConfigError("Time step (dt) must be positive.");
    }
    if (viscosity < 0.0f) {
        throw ConfigError("Viscosity cannot be negative.");
    }
    if (vorticityStrength < 0.0f) {
        throw ConfigError("Vorticity strength cannot be negative.");
    }
    if (dyeDissipation <= 0.0f || dyeDissipation > 1.0f) {
        throw ConfigError("Dye dissipation must be between 0 and 1.");
    }
    if (diffusionIterations < 1 || pressureIterations < 1) {
        throw ConfigError("Solver iterations must be at least 1.");
    }
}
