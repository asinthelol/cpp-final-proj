#ifndef PRESSURE_H
#define PRESSURE_H

#include "core/field.h"
#include "core/config.h"

using namespace std;

// How much fluid is flowing out of each cell
void compute_divergence(const Field& u, const Field& v, Field& divergence);

// Find the pressure that cancels the divergence
void solve_pressure(Field& pressure, const Field& divergence);

// Subtract the pressure push so the fluid doesn't compress
void project(Field& u, Field& v, const Field& pressure);

#endif // PRESSURE_H
