#ifndef STATE_H
#define STATE_H

#include "core/field.h"
#include "core/config.h"

using namespace std;

// === State Grids ===
// All simulation state lives in these grids (NX * NY cells each)

extern Field u;           // Velocity field (x-component)
extern Field v;           // Velocity field (y-component)
extern Field u_temp;      // Temporary buffer for velocity (x-component)
extern Field v_temp;      // Temporary buffer for velocity (y-component)
extern Field pressure;    // Pressure field (for projection step)
extern Field divergence;  // Divergence of velocity field
extern Field vorticity;   // Vorticity field (curl of velocity)
extern Field dye_r;       // Dye field (red channel)
extern Field dye_g;       // Dye field (green channel)
extern Field dye_b;       // Dye field (blue channel)
extern Field dye_r_temp;  // Temporary buffer for dye (red)
extern Field dye_g_temp;  // Temporary buffer for dye (green)
extern Field dye_b_temp;  // Temporary buffer for dye (blue)

#endif // STATE_H
