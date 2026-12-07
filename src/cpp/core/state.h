#ifndef STATE_H
#define STATE_H

#include <vector>
#include "core/config.h"

using namespace std;

// === State Vectors ===
// All simulation state is stored in these 1D arrays (size NX * NY)

extern vector<float> u;           // Velocity field (x-component)
extern vector<float> v;           // Velocity field (y-component)
extern vector<float> u_temp;      // Temporary buffer for velocity (x-component)
extern vector<float> v_temp;      // Temporary buffer for velocity (y-component)
extern vector<float> pressure;    // Pressure field (for projection step)
extern vector<float> divergence;  // Divergence of velocity field
extern vector<float> vorticity;   // Vorticity field (curl of velocity)
extern vector<float> dye_r;       // Dye field (red channel)
extern vector<float> dye_g;       // Dye field (green channel)
extern vector<float> dye_b;       // Dye field (blue channel)
extern vector<float> dye_r_temp;  // Temporary buffer for dye (red)
extern vector<float> dye_g_temp;  // Temporary buffer for dye (green)
extern vector<float> dye_b_temp;  // Temporary buffer for dye (blue)

#endif // STATE_H
