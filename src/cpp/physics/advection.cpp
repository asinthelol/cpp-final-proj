#include "physics/advection.h"
#include "utils/boundary.h"
#include <algorithm>

// Trace back from cell (i, j) and bilinearly sample the field there
static float sample_back(const vector<float>& field,
                         const vector<float>& u, const vector<float>& v,
                         int i, int j, float dt) {
    // Where the fluid at this cell came from, in grid units
    float x = i - u[idx(i, j)] * dt / DX;
    float y = j - v[idx(i, j)] * dt / DX;

    // Stay inside the grid
    x = max(0.5f, min(x, NX - 1.5f));
    y = max(0.5f, min(y, NY - 1.5f));

    int i0 = static_cast<int>(x);
    int j0 = static_cast<int>(y);
    float sx = x - i0;
    float sy = y - j0;

    // Blend the four surrounding cells
    return (1 - sx) * (1 - sy) * field[idx(i0, j0)] +
           sx * (1 - sy) * field[idx(i0 + 1, j0)] +
           (1 - sx) * sy * field[idx(i0, j0 + 1)] +
           sx * sy * field[idx(i0 + 1, j0 + 1)];
}

void advect(vector<float>& u, vector<float>& v,
            vector<float>& u_new, vector<float>& v_new, float dt) {
    for (int j = 1; j < NY - 1; ++j) {
        for (int i = 1; i < NX - 1; ++i) {
            u_new[idx(i, j)] = sample_back(u, u, v, i, j, dt);
            v_new[idx(i, j)] = sample_back(v, u, v, i, j, dt);
        }
    }
    u = u_new;
    v = v_new;
    set_boundary_conditions(u, v);
}

void advect_dye(vector<float>& dye, vector<float>& dye_new,
                const vector<float>& u, const vector<float>& v, float dt) {
    for (int j = 1; j < NY - 1; ++j) {
        for (int i = 1; i < NX - 1; ++i) {
            dye_new[idx(i, j)] = sample_back(dye, u, v, i, j, dt);
        }
    }
    dye = dye_new;
}
