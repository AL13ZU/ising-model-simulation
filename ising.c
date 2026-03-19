#include "ising.h"

int main() {
    /*****************/
    /* Initial Setup */
    /*****************/

    Parameters parameters = { 
        .L = 16, 
        .seed = 42, 
        .configuration_flag = 1, 
        .n_measurements = 100, 
        .n_metropolis_steps = 100, 
        .n_thermalization_steps = 100
    };

    Lattice lattice;

    double *energy, *magnetization, *abs_magnetization;

    ini_ran(parameters.seed);
    initialize_lattice_and_measurements(parameters, &lattice, &energy, &magnetization, &abs_magnetization);

    // Generate the configuration based on the parameters
    generate_configuration(&parameters, lattice.s);
    build_direction_vectors(lattice.xp, lattice.yp, lattice.xm, lattice.ym, lattice.L);

    /**************/
    /* Main logic */
    /**************/

    // TODO

    /************/
    /* Clean up */
    /************/

    // Release allocated memory
    free_lattice_and_measurements(&lattice, energy, magnetization, abs_magnetization);

    return 0;
}