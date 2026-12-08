#include "simulation/simulation.h"
#include "core/state.h"
#include "physics/vorticity.h"
#include "physics/diffusion.h"
#include "physics/advection.h"
#include "physics/pressure.h"
#include "utils/injection.h"

void simulate_step() {
    // 1. Keep swirls alive
    compute_vorticity(u, v, vorticity);
    apply_vorticity_confinement(u, v, vorticity, VORTICITY_STRENGTH, DT);

    // 2. Viscosity
    diffuse(u, v, VISCOSITY, DT);

    // 3. Velocity moves itself (advect copies the result back into u and v)
    advect(u, v, u_temp, v_temp, DT);

    // 4. Remove compression
    compute_divergence(u, v, divergence);
    solve_pressure(pressure, divergence);
    project(u, v, pressure);

    // 5. Dye follows the flow
    advect_dye(dye_r, dye_r_temp, u, v, DT);
    advect_dye(dye_g, dye_g_temp, u, v, DT);
    advect_dye(dye_b, dye_b_temp, u, v, DT);

    // 6. Dye fades
    dissipate_dye(dye_r, DYE_DISSIPATION);
    dissipate_dye(dye_g, DYE_DISSIPATION);
    dissipate_dye(dye_b, DYE_DISSIPATION);
}
