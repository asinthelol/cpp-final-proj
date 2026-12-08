#ifndef ADVECTION_H
#define ADVECTION_H

#include <vector>
#include "core/config.h"

using namespace std;

// Move velocity along with itself (trace back and sample)
void advect(vector<float>& u, vector<float>& v,
            vector<float>& u_new, vector<float>& v_new, float dt);

// Move dye along with the velocity
void advect_dye(vector<float>& dye, vector<float>& dye_new,
                const vector<float>& u, const vector<float>& v, float dt);

#endif // ADVECTION_H
