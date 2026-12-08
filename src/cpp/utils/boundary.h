#ifndef BOUNDARY_H
#define BOUNDARY_H

#include <vector>
#include "core/config.h"

using namespace std;

// Velocity is zero on the edges (like walls!)
void set_boundary_conditions(vector<float>& u, vector<float>& v);

// Pressure edges copy their inner neighbor (no push through walls)
void set_pressure_boundary(vector<float>& p);

#endif // BOUNDARY_H
