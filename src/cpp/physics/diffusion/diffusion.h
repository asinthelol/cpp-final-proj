#ifndef DIFFUSION_H
#define DIFFUSION_H

#include <vector>
#include "../../core/config.h"

using namespace std;

// Diffuse velocity field to simulate viscosity
// Uses Jacobi iteration to solve the diffusion equation implicitly.
// More viscosity = more diffusion = smoother, slower fluid motion.
void diffuse(vector<float>& u, vector<float>& v, float viscosity, float dt);

#endif // DIFFUSION_H
