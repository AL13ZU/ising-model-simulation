#include "ising.h"

void compute_medium_error (Parameters parameters, double beta, double* energy, double* magnetization, double* abs_magnetization, 
    double *energy_mean, double *energy_variance, double *magnetization_mean, double *magnetization_variance, double *abs_magnetization_mean, double *abs_magnetization_variance){

    med_var(energy, parameters.n_measurements, energy_mean, energy_variance);
    med_var(magnetization, parameters.n_measurements, magnetization_mean, magnetization_variance);
    med_var(abs_magnetization, parameters.n_measurements, abs_magnetization_mean, abs_magnetization_variance);
}

void print_results (FILE *f, double beta, double energy_mean, double energy_variance, double magnetization_mean, double magnetization_variance, double abs_magnetization_mean, double abs_magnetization_variance){
    fprintf(f, "%f %f %f %f %f %f %f\n", beta, energy_mean, energy_variance, magnetization_mean, magnetization_variance, abs_magnetization_mean, abs_magnetization_variance);
}

int main() {
    /*****************/
    /* Initial Setup */
    /*****************/

    Parameters parameters = { 
        .L = 64, 
        .seed = 42, 
        .configuration_flag = 1, 
        .n_measurements = 100, 
        .n_metropolis_steps = 1000, 
        .n_thermalization_steps = 2500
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

    //Asegurarse de que el archivo esta vacio (página de los apuntes 200)
    FILE *fout;
    fout = fopen("results/BetaCritico_128.txt", "w");
    fclose(fout);

    //inicializamos beta
    double beta = 0.01;
    initialize_probability_array(&lattice, beta);

    //Termalización del sistema
    for (int i = 0; i < parameters.n_thermalization_steps; i++) {
        metropolis_update(&lattice);
    }

    //Medidas para un beta cte
    measure_observables(&parameters, &lattice, energy, magnetization);

    //Calcular valor absoluto magnetización
    for (int i = 0; i < parameters.n_measurements; i++) {
        abs_magnetization[i] = fabs(magnetization[i]);
    }

    //Computar valores medios y errores
    double energy_mean, energy_variance;
    double magnetization_mean, magnetization_variance;
    double abs_magnetization_mean, abs_magnetization_variance;
    compute_medium_error(parameters, beta, energy, magnetization, abs_magnetization, &energy_mean, &energy_variance, &magnetization_mean, &magnetization_variance, &abs_magnetization_mean, &abs_magnetization_variance);

    //Guardar los resultados
    FILE *f;
    f = fopen("results/BetaCritico_128.txt", "w");
    if(f == NULL)
        printf("No se abre el archivo");
    else{
        print_results(f, beta, energy_mean, energy_variance, magnetization_mean, magnetization_variance, abs_magnetization_mean, abs_magnetization_variance);
    

    int i, N_pasos = 100;
    double beta_max=5;
    //aumentar beta
    double delta_beta = (beta_max-beta)/N_pasos;
    beta = beta + delta_beta;

    //Repetir el proceso
    //beta_max = beta + (delta_beta * N_pasos);
    for(i = 1; i < N_pasos; i++){
        printf("Paso %d\n", i);
        initialize_probability_array(&lattice, beta);

        for (int j = 0; j < parameters.n_thermalization_steps; j++) {
            metropolis_update(&lattice);
        }

        measure_observables(&parameters, &lattice, energy, magnetization);

        for (int j = 0; j < parameters.n_measurements; j++) {
            abs_magnetization[j] = fabs(magnetization[j]);
        }

        compute_medium_error(parameters, beta, energy, magnetization, abs_magnetization, &energy_mean, &energy_variance, &magnetization_mean, &magnetization_variance, &abs_magnetization_mean, &abs_magnetization_variance);

        print_results(f, beta, energy_mean, energy_variance, magnetization_mean, magnetization_variance, abs_magnetization_mean, abs_magnetization_variance);

        beta = beta + delta_beta;
    }

    //disminuir beta
    beta = beta - delta_beta;

        //Repetir el proceso hacia atras
        for(i = 1; i < N_pasos; i++){
            initialize_probability_array(&lattice, beta);

            for (int j = 0; j < parameters.n_thermalization_steps; j++) {
                metropolis_update(&lattice);
            }

            measure_observables(&parameters, &lattice, energy, magnetization);

            for (int j = 0; j < parameters.n_measurements; j++) {
                abs_magnetization[j] = fabs(magnetization[j]);
            }

            compute_medium_error(parameters, beta, energy, magnetization, abs_magnetization, &energy_mean, &energy_variance, &magnetization_mean, &magnetization_variance, &abs_magnetization_mean, &abs_magnetization_variance);

            print_results(f, beta, energy_mean, energy_variance, magnetization_mean, magnetization_variance, abs_magnetization_mean, abs_magnetization_variance);

            beta = beta - delta_beta;
        }

        fclose(f);

    }
    /************/
    /* Clean up */
    /************/

    // Release allocated memory
    free_lattice_and_measurements(&lattice, energy, magnetization, abs_magnetization);

    return 0;
}