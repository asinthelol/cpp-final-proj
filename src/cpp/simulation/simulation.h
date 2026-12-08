#ifndef SIMULATION_H
#define SIMULATION_H

// Run one full step on the global state in core/state.h:
// vorticity -> diffusion -> advection -> pressure -> dye advection -> dye fade
void simulate_step();

#endif // SIMULATION_H
