#include "ising.h"

/**
 * Calculates the mean and variance of a given series of measurements.
 * The results are stored in the variables pointed to by 'mean' and 'variance'.
 */
void med_var(double* data, int n, double* mean, double* variance)
{
    double M, V ; //creo dos variables nuevas para evitar conflictos con punteros
    M = 0 ;
    V = 0 ;
    //MEDIA
    for(int i=0; i<n; i++){
        M += data[i] ;
    }
    M = M/n ;
    //VARIANZA
    for(int i=0; i<n; i++){
        V += data[i]*data[i] ;
    }
    V = V/n - M*M ;
    V = n*V/(n-1) ;
    *mean = M ;
    *variance = V ;
}

/**
 * Calculates the normalized histogram of a given series of measurements.
 */
void histogram(double* data, int n_data, double* hist, int n_bins, double* delta, double* min, double* max)
{
}

#ifdef DEBUG_ANALYSIS
void print_debug_analysis(Parameters parameters, double* energy, double* magnetization, double* abs_magnetization) {
    double energy_mean, energy_variance;
    double magnetization_mean, magnetization_variance;
    double abs_magnetization_mean, abs_magnetization_variance;

    med_var(energy, parameters.n_measurements, &energy_mean, &energy_variance);
    med_var(magnetization, parameters.n_measurements, &magnetization_mean, &magnetization_variance);
    med_var(abs_magnetization, parameters.n_measurements, &abs_magnetization_mean, &abs_magnetization_variance);

    printf("Debugging Analysis:\n");

    printf("Measurements:\n\n");
    printf("\tEnergy: mean = %lf, variance = %lf\n", energy_mean, energy_variance);
    printf("\tSpecific Heat: %lf\n", 2 * parameters.L * parameters.L * energy_variance);
    printf("\tMagnetization: mean = %lf, variance = %lf\n", magnetization_mean, magnetization_variance);
    printf("\tSusceptibility: %lf\n", parameters.L * parameters.L * magnetization_variance);
    printf("\tAbs Magnetization: mean = %lf, variance = %lf\n", abs_magnetization_mean, abs_magnetization_variance);
    printf("\tAbs Susceptibility: %lf\n", parameters.L * parameters.L * abs_magnetization_variance);
    printf("\n");
}

void print_analysis_histogram(double* energy, double* magnetization, int n_measurements) {
    int n_bins = 20;
    double* hist = (double*)malloc(n_bins * sizeof(double));
    double delta, min, max;
    char filename[256];

    histogram(energy, n_measurements, hist, n_bins, &delta, &min, &max);
    sprintf(filename, "results/energy_histogram_L%d.txt", parameters.L);
    save_histogram(filename, hist, n_bins, delta, min);

    histogram(magnetization, n_measurements, hist, n_bins, &delta, &min, &max);
    sprintf(filename, "results/magnetization_histogram_L%d.txt", parameters.L);
    save_histogram(filename, hist, n_bins, delta, min);

    free(hist);
}

int main() {
    // Declare and initialize parameters and lattice
    Parameters parameters = { .L = 16, .seed = 42, .configuration_flag = 0, .n_measurements = 100 };
    Lattice lattice;

    double *energy, *magnetization, *abs_magnetization ;

    ini_ran(parameters.seed);
    initialize_lattice_and_measurements(parameters, &lattice, &energy, &magnetization, &abs_magnetization);

    // Generate the configuration based on the parameters
    generate_configuration(&parameters, lattice.s);
    build_direction_vectors(lattice.xp, lattice.yp, lattice.xm, lattice.ym, lattice.L);

    // Measure n_measurements times the energy and magnetization of the system
    measure_observables(&parameters, &lattice, energy, magnetization);

    // Get absolute value of magnetization
    for (int i = 0; i < parameters.n_measurements; i++) {
        abs_magnetization[i] = fabs(magnetization[i]);
    }

    // Compute and print the observables
    print_debug_analysis(parameters, energy, magnetization, abs_magnetization);
    if (parameters.configuration_flag == 0) {
        print_analysis_histogram(energy, magnetization, parameters.n_measurements);
    }

    // Release allocated memory
    free_lattice_and_measurements(&lattice, energy, magnetization, abs_magnetization);

    return 0;
}
#endif