#ifndef ADVECTION_H
#define ADVECTION_H

#include "core/field.h"
#include "core/config.h"

using namespace std;

// Move velocity along with itself (trace back and sample)
void advect(Field& u, Field& v,
            Field& u_new, Field& v_new, float dt);

// Move dye along with the velocity
void advect_dye(Field& dye, Field& dye_new,
                const Field& u, const Field& v, float dt);

#endif // ADVECTION_H
