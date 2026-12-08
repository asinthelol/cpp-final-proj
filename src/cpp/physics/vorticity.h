#ifndef VORTICITY_H
#define VORTICITY_H

#include "core/field.h"
#include "core/config.h"

using namespace std;

// How much the fluid is spinning at each cell
void compute_vorticity(const Field& u, const Field& v, Field& vort);

// Push the fluid to keep small swirls from fading out
void apply_vorticity_confinement(Field& u, Field& v,
                                 const Field& vort, float strength, float dt);

#endif // VORTICITY_H
