#include <iostream>
#include <cstring>
#include "core/config.h"
#include "core/state.h"
#include "simulation/simulation.h"
#include "utils/injection.h"
#include "core/errors.h"

#ifdef __EMSCRIPTEN__
#include <emscripten/bind.h>
#endif

using namespace std;

// Initialize simulation
void init_simulation() {
    u.fill(0.0f);
    v.fill(0.0f);
    dye_r.fill(0.0f);
    dye_g.fill(0.0f);
    dye_b.fill(0.0f);
    pressure.fill(0.0f);
    divergence.fill(0.0f);
}

// Run one simulation step
void step() {
    try {
        simulate_step();
    } catch (const GridMismatchError& e) {
        // Grids are out of sync, so start over instead of crashing
        cerr << "Grid error, resetting: " << e.what() << endl;
        init_simulation();
    }
}

// Get dye data pointers for rendering
size_t get_dye_r_ptr() {
    return reinterpret_cast<size_t>(dye_r.data());
}

size_t get_dye_g_ptr() {
    return reinterpret_cast<size_t>(dye_g.data());
}

size_t get_dye_b_ptr() {
    return reinterpret_cast<size_t>(dye_b.data());
}

// Get grid dimensions
int get_grid_width() { return NX; }
int get_grid_height() { return NY; }
int get_grid_size() { return NX * NY; }

// Fast bulk memory copy for rendering
void copy_dye_to_buffers(size_t r_dest, size_t g_dest, size_t b_dest) {
    float* r_ptr = reinterpret_cast<float*>(r_dest);
    float* g_ptr = reinterpret_cast<float*>(g_dest);
    float* b_ptr = reinterpret_cast<float*>(b_dest);
    
    size_t size = NX * NY;
    memcpy(r_ptr, dye_r.data(), size * sizeof(float));
    memcpy(g_ptr, dye_g.data(), size * sizeof(float));
    memcpy(b_ptr, dye_b.data(), size * sizeof(float));
}

// Inject fluid with mouse
void inject_fluid(int grid_x, int grid_y, float vel_x, float vel_y, 
                  float color_r, float color_g, float color_b, 
                  int brush_radius, float dye_amount) {
    if (grid_x < 1 || grid_x >= NX - 1 || grid_y < 1 || grid_y >= NY - 1) {
        return;
    }
    
    try {
        GaussianBrush velocity_brush(brush_radius);
        LinearBrush dye_brush(brush_radius);

        inject_velocity(u, v, grid_x, grid_y, vel_x, vel_y, velocity_brush);
        inject_dye(dye_r, dye_g, dye_b, grid_x, grid_y, color_r, color_g, color_b, dye_amount, dye_brush);
    } catch (const ConfigError& e) {
        // Bad brush settings: skip this stroke
        cerr << "Skipped stroke: " << e.what() << endl;
    }
}

// testing
#ifndef __EMSCRIPTEN__
int main() {
    try {
        init_simulation();

        for (int j = 40; j < 60; j++) {
            for (int i = 40; i < 60; i++) {
                u[idx(i, j)] = 10.0f;
                dye_r[idx(i, j)] = 1.0f;
                dye_g[idx(i, j)] = 1.0f;
                dye_b[idx(i, j)] = 1.0f;
            }
        }

        // A stroke with radius 0 is rejected and skipped (shows ConfigError being caught)
        inject_fluid(128, 128, 5.0f, 0.0f, 1.0f, 1.0f, 1.0f, 0, 1.0f);

        for (int step_num = 0; step_num < 1000; step_num++) {
            step();
            if (step_num % 100 == 0) {
                cout << "Step " << step_num << endl;
            }
        }
    } catch (const SimulationError& e) {
        // Catches any simulation error that wasn't handled above
        cerr << "Simulation failed: " << e.what() << endl;
        return 1;
    }

    return 0;
}
#endif

// Emscripten bindings
#ifdef __EMSCRIPTEN__
EMSCRIPTEN_BINDINGS(FluidSimulation) {
    emscripten::function("init", &init_simulation);
    emscripten::function("step", &step);
    emscripten::function("getDyeRPtr", &get_dye_r_ptr);
    emscripten::function("getDyeGPtr", &get_dye_g_ptr);
    emscripten::function("getDyeBPtr", &get_dye_b_ptr);
    emscripten::function("getGridWidth", &get_grid_width);
    emscripten::function("getGridHeight", &get_grid_height);
    emscripten::function("getGridSize", &get_grid_size);
    emscripten::function("copyDyeToBuffers", &copy_dye_to_buffers);
    emscripten::function("injectFluid", &inject_fluid);
    emscripten::function("reset", &init_simulation);
}
#endif
