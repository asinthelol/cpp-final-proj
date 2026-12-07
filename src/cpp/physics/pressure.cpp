#include "physics/pressure.h"
#include "utils/boundary.h"

void compute_divergence(const vector<float>& u, const vector<float>& v, vector<float>& divergence) {
    for (int j = 1; j < NY - 1; j++) {
        for (int i = 1; i < NX - 1; i++) {
            float du = u[idx(i + 1, j)] - u[idx(i - 1, j)];
            float dv = v[idx(i, j + 1)] - v[idx(i, j - 1)];
            divergence[idx(i, j)] = 0.5f * DX * (du + dv);
        }
    }
}

void solve_pressure(vector<float>& pressure, const vector<float>& divergence) {
    vector<float> p_new = pressure;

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

        // Edges copy their inner neighbor (zero gradient)
        for (int j = 0; j < NY; j++) {
            p_new[idx(0, j)] = p_new[idx(1, j)];
            p_new[idx(NX - 1, j)] = p_new[idx(NX - 2, j)];
        }
        for (int i = 0; i < NX; i++) {
            p_new[idx(i, 0)] = p_new[idx(i, 1)];
            p_new[idx(i, NY - 1)] = p_new[idx(i, NY - 2)];
        }

        pressure = p_new;
    }
}

void project(vector<float>& u, vector<float>& v, const vector<float>& pressure) {
    float scale = 0.5f / DX / DENSITY;
    for (int j = 1; j < NY - 1; j++) {
        for (int i = 1; i < NX - 1; i++) {
            u[idx(i, j)] -= scale * (pressure[idx(i + 1, j)] - pressure[idx(i - 1, j)]);
            v[idx(i, j)] -= scale * (pressure[idx(i, j + 1)] - pressure[idx(i, j - 1)]);
        }
    }
    set_boundary_conditions(u, v);
}
