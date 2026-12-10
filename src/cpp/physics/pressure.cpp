#include "physics/pressure.h"
#include "utils/boundary.h"

void compute_divergence(const Field& u, const Field& v, Field& divergence) {
    for (int j = 1; j < NY - 1; j++) {
        for (int i = 1; i < NX - 1; i++) {
            float du = u[idx(i + 1, j)] - u[idx(i - 1, j)];
            float dv = v[idx(i, j + 1)] - v[idx(i, j - 1)];
            divergence[idx(i, j)] = 0.5f * DX * (du + dv);
        }
    }
}

void solve_pressure(Field& pressure, const Field& divergence) {
    Field p_new = pressure;

    for (int iter = 0; iter < 10; iter++) {
        // Each cell becomes the average of its neighbors minus divergence
        for (int j = 1; j < NY - 1; j++) {
            for (int i = 1; i < NX - 1; i++) {
                p_new[idx(i, j)] = 0.25f *
                    (pressure[idx(i - 1, j)] + pressure[idx(i + 1, j)] +
                     pressure[idx(i, j - 1)] + pressure[idx(i, j + 1)] -
                     divergence[idx(i, j)]);
            }
        }

        set_pressure_boundary(p_new);

        // Make the new pressure current without copying
        pressure.swap(p_new);
    }
}

void project(Field& u, Field& v, const Field& pressure) {
    float scale = 0.5f / DX / DENSITY;
    for (int j = 1; j < NY - 1; j++) {
        for (int i = 1; i < NX - 1; i++) {
            u[idx(i, j)] -= scale * (pressure[idx(i + 1, j)] - pressure[idx(i - 1, j)]);
            v[idx(i, j)] -= scale * (pressure[idx(i, j + 1)] - pressure[idx(i, j - 1)]);
        }
    }
    set_boundary_conditions(u, v);
}
