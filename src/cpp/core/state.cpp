#include "core/state.h"

// Initialize state vectors
vector<float> u(NX * NY, 0.0f);
vector<float> v(NX * NY, 0.0f);
vector<float> u_temp(NX * NY);
vector<float> v_temp(NX * NY);
vector<float> pressure(NX * NY, 0.0f);
vector<float> divergence(NX * NY, 0.0f);
vector<float> vorticity(NX * NY, 0.0f);
vector<float> dye_r(NX * NY, 0.0f);
vector<float> dye_g(NX * NY, 0.0f);
vector<float> dye_b(NX * NY, 0.0f);
vector<float> dye_r_temp(NX * NY);
vector<float> dye_g_temp(NX * NY);
vector<float> dye_b_temp(NX * NY);
