#ifndef VORTICITY_H
#define VORTICITY_H

#include <vector>
#include "core/config.h"

using namespace std;

// How much the fluid is spinning at each cell
void compute_vorticity(const vector<float>& u, const vector<float>& v, vector<float>& vort);

// Push the fluid to keep small swirls from fading out
void apply_vorticity_confinement(vector<float>& u, vector<float>& v,
                                 const vector<float>& vort, float strength, float dt);

#endif // VORTICITY_H
