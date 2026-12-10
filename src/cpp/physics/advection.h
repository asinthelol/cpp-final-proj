#ifndef ADVECTION_H
#define ADVECTION_H

#include "core/field.h"
#include "core/config.h"

using namespace std;

// Move velocity along with itself (trace back and sample)
// u_new and v_new are scratch space; they end up holding the old velocity
void advect(Field& u, Field& v,
            Field& u_new, Field& v_new, float dt);

// Move all three dye colors along with the velocity
// The *_new grids are scratch space; they end up holding the old dye
void advect_dye(Field& dye_r, Field& dye_g, Field& dye_b,
                Field& r_new, Field& g_new, Field& b_new,
                const Field& u, const Field& v, float dt);

#endif // ADVECTION_H
