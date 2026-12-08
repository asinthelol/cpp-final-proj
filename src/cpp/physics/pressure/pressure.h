#ifndef PRESSURE_H
#define PRESSURE_H

#include <vector>
#include "../../core/config.h"

using namespace std;

// Compute divergence of velocity field (∇·u = ∂u/∂x + ∂v/∂y)
// Non-zero divergence means fluid is compressing/expanding.
// We need this to be zero for incompressible flow.
void compute_divergence(const vector<float>& u, const vector<float>& v, vector<float>& divergence);

// Solve pressure Poisson equation using Jacobi iteration
// Finds pressure field that will make velocity divergence-free.
// 10 iterations for balance between accuracy and performance.
void solve_pressure(vector<float>& pressure, const vector<float>& divergence);

// Project velocity to be divergence-free by subtracting pressure gradient
// This enforces incompressibility: ∇·u = 0
// Core of Helmholtz-Hodge decomposition.
void project(vector<float>& u, vector<float>& v, const vector<float>& pressure);

#endif // PRESSURE_H
