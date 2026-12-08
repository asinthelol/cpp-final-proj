#ifndef INJECTION_H
#define INJECTION_H

#include "core/field.h"
#include "core/config.h"

using namespace std;

// Inject colored dye at grid position with linear falloff brush
// Linear falloff (1 - distance/radius) creates smoother, gentler painting
// than Gaussian. Clamps values to prevent overflow.
void inject_dye(Field& dye_r, Field& dye_g, Field& dye_b,
                int i, int j, float r, float g, float b, float amount, int radius);

// Inject velocity impulse at grid position with Gaussian smooth brush
// Creates momentum transfer from mouse/touch input.
// Gaussian falloff prevents sharp discontinuities in velocity field.
void inject_velocity(Field& u, Field& v,
                     int i, int j, float vel_u, float vel_v, int radius);

// Fade dye over time to simulate natural dissipation
// Prevents dye from accumulating forever.
// Clamps very small values to zero to prevent lingering artifacts.
void dissipate_dye(Field& dye, float rate);

#endif // INJECTION_H
