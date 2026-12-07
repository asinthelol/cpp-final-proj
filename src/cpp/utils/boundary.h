#ifndef BOUNDARY_H
#define BOUNDARY_H

#include <vector>
#include "core/config.h"

using namespace std;

// Set velocity boundary conditions (no-slip walls)
// Enforces zero velocity at domain boundaries.
// Simulates solid walls that fluid cannot pass through.
void set_boundary_conditions(vector<float>& u, vector<float>& v);

#endif // BOUNDARY_H
