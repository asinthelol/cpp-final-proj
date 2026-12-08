#ifndef DIFFUSION_H
#define DIFFUSION_H

#include "core/field.h"
#include "core/config.h"

using namespace std;

// Blur velocity to simulate viscosity
void diffuse(Field& u, Field& v, float viscosity, float dt);

#endif // DIFFUSION_H
