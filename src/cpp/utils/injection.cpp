#include "utils/injection.h"
#include <cmath>
#include <algorithm>

void inject_dye(vector<float>& dye_r, vector<float>& dye_g, vector<float>& dye_b,
                int i, int j, float r, float g, float b, float amount, int radius) {
    for (int dj = -radius; dj <= radius; dj++) {
        for (int di = -radius; di <= radius; di++) {
            int ni = i + di;
            int nj = j + dj;
            
            // Make sure the cell is inside the grid
            if (ni >= 1 && ni < NX - 1 && nj >= 1 && nj < NY - 1) {
                // Reduce the amount of dye added based on distance
                float dist = sqrt(di * di + dj * dj);
                float falloff = max(0.0f, 1.0f - dist / (radius + 0.5f));
                
                // Add dye to each color channel
                int k = idx(ni, nj);
                dye_r[k] = min(dye_r[k] + r * amount * falloff, 1.0f);
                dye_g[k] = min(dye_g[k] + g * amount * falloff, 1.0f);
                dye_b[k] = min(dye_b[k] + b * amount * falloff, 1.0f);
            }
        }
    }
}

void inject_velocity(vector<float>& u, vector<float>& v,
                     int i, int j, float vel_u, float vel_v, int radius) {
    for (int dj = -radius; dj <= radius; dj++) {
        for (int di = -radius; di <= radius; di++) {
            int ni = i + di;
            int nj = j + dj;
            
            // Make sure the cell is inside the grid
            if (ni >= 1 && ni < NX - 1 && nj >= 1 && nj < NY - 1) {
                // Apply less velocity to cells farther from the center
                float dist = sqrt(di * di + dj * dj);
                float falloff = exp(-dist * dist / (radius * radius * 0.5f));
                
                u[idx(ni, nj)] += vel_u * falloff;
                v[idx(ni, nj)] += vel_v * falloff;
            }
        }
    }
}

void dissipate_dye(vector<float>& dye, float rate) {
    for (int i = 0; i < NX * NY; i++) {
        dye[i] *= rate;
        // Remove dye when its value becomes very small
        if (dye[i] < 0.0001f) dye[i] = 0.0f;
    }
}
