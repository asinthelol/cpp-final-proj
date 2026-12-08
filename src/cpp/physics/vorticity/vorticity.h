#ifndef VORTICITY_H
#define VORTICITY_H

#include <vector>
#include "../../core/config.h"

using namespace std;

// Compute vorticity (curl of velocity field: ω = ∂v/∂x - ∂u/∂y)
// Measures how much the fluid is rotating at each point.
// Higher vorticity = more swirling motion.
void compute_vorticity(const vector<float>& u, const vector<float>& v, vector<float>& vort);

// Apply vorticity confinement to add rotational energy back into the simulation
// Counters numerical dissipation that dampens swirls and turbulence.
// Higher strength creates more detailed, turbulent flow with flame-like tendrils.
void apply_vorticity_confinement(vector<float>& u, vector<float>& v, 
                                  const vector<float>& vort, float strength, float dt);

#endif // VORTICITY_H
