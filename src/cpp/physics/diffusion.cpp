#include "physics/diffusion.h"
#include "utils/boundary.h"

// Average a cell with its four neighbors, weighted by alpha
static float jacobi_step(const Field& old, const Field& cur,
                         int i, int j, float alpha, float beta) {
    return (old[idx(i, j)] * alpha +
            cur[idx(i - 1, j)] + cur[idx(i + 1, j)] +
            cur[idx(i, j - 1)] + cur[idx(i, j + 1)]) / beta;
}

void diffuse(Field& u, Field& v, float viscosity, float dt) {
    // Skip when the blur per step is too small to see
    if (viscosity * dt / (DX * DX) < MIN_DIFFUSION) return;

    float alpha = DX * DX / (viscosity * dt);
    float beta = 4.0f + alpha;

    Field u_new = u;
    Field v_new = v;

    for (int iter = 0; iter < 3; iter++) {
        for (int j = 1; j < NY - 1; j++) {
            for (int i = 1; i < NX - 1; i++) {
                u_new[idx(i, j)] = jacobi_step(u, u_new, i, j, alpha, beta);
                v_new[idx(i, j)] = jacobi_step(v, v_new, i, j, alpha, beta);
            }
        }
        set_boundary_conditions(u_new, v_new);
    }

    // Make the result current without copying
    u.swap(u_new);
    v.swap(v_new);
}
