#ifndef BOUNDARY_H
#define BOUNDARY_H

#include "core/field.h"
#include "core/config.h"

using namespace std;

// Velocity is zero on the edges (like walls!)
void set_boundary_conditions(Field& u, Field& v);

// Pressure edges copy their inner neighbor (no push through walls)
void set_pressure_boundary(Field& p);

#endif // BOUNDARY_H
