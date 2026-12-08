#include "core/state.h"

// Every grid starts at NX * NY cells, all zero
Field u, v, u_temp, v_temp;
Field pressure, divergence, vorticity;
Field dye_r, dye_g, dye_b;
Field dye_r_temp, dye_g_temp, dye_b_temp;
