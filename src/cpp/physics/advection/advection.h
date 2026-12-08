#ifndef ADVECTION_H
#define ADVECTION_H

#include <vector>
#include "../../core/config.h"

using namespace std;

// Advect velocity field using Semi-Lagrangian method
// This transports velocity by tracing particles backward in time,
// then interpolating velocity values at those locations.
// Maintains stability even with large time steps.
void advect(vector<float>& u, vector<float>& v,
            vector<float>& u_new, vector<float>& v_new, float dt);

// Advect dye with the velocity field (same Semi-Lagrangian method)
// Dye passively follows the flow, creating visual trails.
// Uses bilinear interpolation for smooth results.
void advect_dye(vector<float>& dye, vector<float>& dye_new, 
                const vector<float>& u, const vector<float>& v, float dt);

#endif // ADVECTION_H
