#include "physics/diffusion.h"
#include "utils/boundary.h"

// Average a cell with its four neighbors, weighted by alpha
static float jacobi_step(const vector<float>& old, const vector<float>& cur,
                         int i, int j, float alpha, float beta) {
    return (old[idx(i, j)] * alpha +
            cur[idx(i - 1, j)] + cur[idx(i + 1, j)] +
            cur[idx(i, j - 1)] + cur[idx(i, j + 1)]) / beta;
}

void diffuse(vector<float>& u, vector<float>& v, float viscosity, float dt) {
    float alpha = DX * DX / (viscosity * dt);
    float beta = 4.0f + alpha;

    vector<float> u_new = u;
    vector<float> v_new = v;

    for (int iter = 0; iter < 3; iter++) {
        for (int j = 1; j < NY - 1; j++) {
            for (int i = 1; i < NX - 1; i++) {
                u_new[idx(i, j)] = jacobi_step(u, u_new, i, j, alpha, beta);
                v_new[idx(i, j)] = jacobi_step(v, v_new, i, j, alpha, beta);
            }
        }
        set_boundary_conditions(u_new, v_new);
    }

    u = u_new;
    v = v_new;
}
