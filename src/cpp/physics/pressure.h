#ifndef PRESSURE_H
#define PRESSURE_H

#include <vector>
#include "core/config.h"

using namespace std;

// How much fluid is flowing out of each cell
void compute_divergence(const vector<float>& u, const vector<float>& v, vector<float>& divergence);

// Find the pressure that cancels the divergence
void solve_pressure(vector<float>& pressure, const vector<float>& divergence);

// Subtract the pressure push so the fluid doesn't compress
void project(vector<float>& u, vector<float>& v, const vector<float>& pressure);

#endif // PRESSURE_H
