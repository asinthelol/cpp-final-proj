#include "utils/injection.h"
#include "core/errors.h"
#include <cmath>
#include <algorithm>
#include <string>

Brush::Brush(int radius) : radius_(radius) {
    // Checks that the brush has a usable size
    if (radius <= 0) {
        throw ConfigError("Brush radius must be positive, got " + to_string(radius));
    }
}

Brush::~Brush() {
    // Virtual so derived brushes are cleaned up correctly
}

float LinearBrush::falloff(float dist) const {
    return max(0.0f, 1.0f - dist / (radius_ + 0.5f));
}

float GaussianBrush::falloff(float dist) const {
    return exp(-dist * dist / (radius_ * radius_ * 0.5f));
}

void inject_dye(Field& dye_r, Field& dye_g, Field& dye_b,
                int i, int j, float r, float g, float b, float amount, const Brush& brush) {
    int radius = brush.radius();
    for (int dj = -radius; dj <= radius; dj++) {
        for (int di = -radius; di <= radius; di++) {
            int ni = i + di;
            int nj = j + dj;

            // Make sure the cell is inside the grid
            if (ni >= 1 && ni < NX - 1 && nj >= 1 && nj < NY - 1) {
                // Reduce the amount of dye added based on distance
                float dist = sqrt(di * di + dj * dj);
                float falloff = brush.falloff(dist);

                // Add dye to each color channel
                int k = idx(ni, nj);
                dye_r[k] = min(dye_r[k] + r * amount * falloff, 1.0f);
                dye_g[k] = min(dye_g[k] + g * amount * falloff, 1.0f);
                dye_b[k] = min(dye_b[k] + b * amount * falloff, 1.0f);
            }
        }
    }
}

void inject_velocity(Field& u, Field& v,
                     int i, int j, float vel_u, float vel_v, const Brush& brush) {
    int radius = brush.radius();
    for (int dj = -radius; dj <= radius; dj++) {
        for (int di = -radius; di <= radius; di++) {
            int ni = i + di;
            int nj = j + dj;

            // Make sure the cell is inside the grid
            if (ni >= 1 && ni < NX - 1 && nj >= 1 && nj < NY - 1) {
                // Apply less velocity to cells farther from the center
                float dist = sqrt(di * di + dj * dj);
                float falloff = brush.falloff(dist);

                u[idx(ni, nj)] += vel_u * falloff;
                v[idx(ni, nj)] += vel_v * falloff;
            }
        }
    }
}

void dissipate_dye(Field& dye, float rate) {
    dye *= rate;

    // Remove dye when its value becomes very small
    for (int k = 0; k < dye.size(); k++) {
        if (dye[k] < 0.0001f) dye[k] = 0.0f;
    }
}
