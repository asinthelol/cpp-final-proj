#ifndef DIFFUSION_H
#define DIFFUSION_H

#include <vector>
#include "core/config.h"

using namespace std;

// Blur velocity to simulate viscosity
void diffuse(vector<float>& u, vector<float>& v, float viscosity, float dt);

#endif // DIFFUSION_H
