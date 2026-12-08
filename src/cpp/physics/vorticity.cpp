#include "physics/vorticity.h"
#include <cmath>

void compute_vorticity(const vector<float>& u, const vector<float>& v, vector<float>& vort) {
    for (int j = 1; j < NY - 1; j++) {
        for (int i = 1; i < NX - 1; i++) {
            float dv_dx = 0.5f * (v[idx(i + 1, j)] - v[idx(i - 1, j)]);
            float du_dy = 0.5f * (u[idx(i, j + 1)] - u[idx(i, j - 1)]);
            vort[idx(i, j)] = dv_dx - du_dy;
        }
    }
}

void apply_vorticity_confinement(vector<float>& u, vector<float>& v,
                                 const vector<float>& vort, float strength, float dt) {
    for (int j = 2; j < NY - 2; j++) {
        for (int i = 2; i < NX - 2; i++) {
            // Direction toward stronger spin
            float gx = 0.5f * (abs(vort[idx(i + 1, j)]) - abs(vort[idx(i - 1, j)]));
            float gy = 0.5f * (abs(vort[idx(i, j + 1)]) - abs(vort[idx(i, j - 1)]));
            float len = sqrt(gx * gx + gy * gy) + 1e-5f;

            // Push sideways to that direction to keep swirls alive
            float force = vort[idx(i, j)] * strength * dt / len;
            u[idx(i, j)] += gy * force;
            v[idx(i, j)] -= gx * force;
        }
    }
}
