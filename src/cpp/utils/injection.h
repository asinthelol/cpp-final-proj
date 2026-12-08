#ifndef INJECTION_H
#define INJECTION_H

#include <vector>
#include "core/config.h"

using namespace std;

// Inject colored dye at grid position with linear falloff brush
// Linear falloff (1 - distance/radius) creates smoother, gentler painting
// than Gaussian. Clamps values to prevent overflow.
void inject_dye(vector<float>& dye_r, vector<float>& dye_g, vector<float>& dye_b,
                int i, int j, float r, float g, float b, float amount, int radius);

// Inject velocity impulse at grid position with Gaussian smooth brush
// Creates momentum transfer from mouse/touch input.
// Gaussian falloff prevents sharp discontinuities in velocity field.
void inject_velocity(vector<float>& u, vector<float>& v,
                     int i, int j, float vel_u, float vel_v, int radius);

// Fade dye over time to simulate natural dissipation
// Prevents dye from accumulating forever.
// Clamps very small values to zero to prevent lingering artifacts.
void dissipate_dye(vector<float>& dye, float rate);

#endif // INJECTION_H
