#include "physics/advection.h"
#include "utils/boundary.h"
#include <algorithm>

// Stores the grid position traced back to and the interpolation offsets
struct BackTrace {
    int i0, j0;
    float sx, sy;
};

// Find where the fluid at cell (i, j) came from
static BackTrace trace_back(const Field& u, const Field& v, int i, int j, float dt) {
    // Calculate the previous position using the velocity
    float x = i - u[idx(i, j)] * dt / DX;
    float y = j - v[idx(i, j)] * dt / DX;

    // Stay inside the grid
    x = max(0.5f, min(x, NX - 1.5f));
    y = max(0.5f, min(y, NY - 1.5f));

    int i0 = static_cast<int>(x);
    int j0 = static_cast<int>(y);
    return { i0, j0, x - i0, y - j0 };
}

// Interpolate the value from the four surrounding cells
static float sample(const Field& f, const BackTrace& t) {
    return (1 - t.sx) * (1 - t.sy) * f(t.i0, t.j0) +
           t.sx * (1 - t.sy) * f(t.i0 + 1, t.j0) +
           (1 - t.sx) * t.sy * f(t.i0, t.j0 + 1) +
           t.sx * t.sy * f(t.i0 + 1, t.j0 + 1);
}

void advect(Field& u, Field& v,
            Field& u_new, Field& v_new, float dt) {
    for (int j = 1; j < NY - 1; ++j) {
        for (int i = 1; i < NX - 1; ++i) {
            // Trace back to find the previous position
            BackTrace t = trace_back(u, v, i, j, dt);
            u_new(i, j) = sample(u, t);
            v_new(i, j) = sample(v, t);
        }
    }

    // Swap the old and new velocity fields
    u.swap(u_new);
    v.swap(v_new);
    set_boundary_conditions(u, v);
}

void advect_dye(Field& dye_r, Field& dye_g, Field& dye_b,
                Field& r_new, Field& g_new, Field& b_new,
                const Field& u, const Field& v, float dt) {
    for (int j = 1; j < NY - 1; ++j) {
        for (int i = 1; i < NX - 1; ++i) {
            // Trace back once for all three color channels
            BackTrace t = trace_back(u, v, i, j, dt);
            r_new(i, j) = sample(dye_r, t);
            g_new(i, j) = sample(dye_g, t);
            b_new(i, j) = sample(dye_b, t);
        }
    }

    // Swap the old and new dye fields
    dye_r.swap(r_new);
    dye_g.swap(g_new);
    dye_b.swap(b_new);
}
