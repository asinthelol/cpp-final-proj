#include <iostream>
#include <algorithm>
#include <cstring>
#include "core/config.h"
#include "core/state.h"
#include "simulation/simulation.h"
#include "utils/injection.h"

#ifdef __EMSCRIPTEN__
#include <emscripten/bind.h>
#endif

using namespace std;

// Initialize simulation
void init_simulation() {
    fill(u.begin(), u.end(), 0.0f);
    fill(v.begin(), v.end(), 0.0f);
    fill(dye_r.begin(), dye_r.end(), 0.0f);
    fill(dye_g.begin(), dye_g.end(), 0.0f);
    fill(dye_b.begin(), dye_b.end(), 0.0f);
    fill(pressure.begin(), pressure.end(), 0.0f);
    fill(divergence.begin(), divergence.end(), 0.0f);
}

// Run one simulation step
void step() {
    simulate_step();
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
    
    inject_velocity(u, v, grid_x, grid_y, vel_x, vel_y, brush_radius);
    inject_dye(dye_r, dye_g, dye_b, grid_x, grid_y, color_r, color_g, color_b, dye_amount, brush_radius);
}

// Standalone C++ testing
#ifndef __EMSCRIPTEN__
int main() {
    init_simulation();
    
    for (int j = 40; j < 60; j++) {
        for (int i = 40; i < 60; i++) {
            u[idx(i, j)] = 10.0f;
            dye_r[idx(i, j)] = 1.0f;
            dye_g[idx(i, j)] = 1.0f;
            dye_b[idx(i, j)] = 1.0f;
        }
    }
    
    for (int step_num = 0; step_num < 1000; step_num++) {
        step();
        if (step_num % 100 == 0) {
            cout << "Step " << step_num << endl;
        }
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
