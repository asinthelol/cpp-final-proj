#include "utils/boundary.h"

void set_boundary_conditions(vector<float>& u, vector<float>& v) {
    for (int j = 0; j < NY; ++j) {
        u[idx(0, j)] = u[idx(NX - 1, j)] = 0.0f;
        v[idx(0, j)] = v[idx(NX - 1, j)] = 0.0f;
    }
    for (int i = 0; i < NX; ++i) {
        u[idx(i, 0)] = u[idx(i, NY - 1)] = 0.0f;
        v[idx(i, 0)] = v[idx(i, NY - 1)] = 0.0f;
    }
}

void set_pressure_boundary(vector<float>& p) {
    for (int j = 0; j < NY; ++j) {
        p[idx(0, j)] = p[idx(1, j)];
        p[idx(NX - 1, j)] = p[idx(NX - 2, j)];
    }
    for (int i = 0; i < NX; ++i) {
        p[idx(i, 0)] = p[idx(i, 1)];
        p[idx(i, NY - 1)] = p[idx(i, NY - 2)];
    }
}
