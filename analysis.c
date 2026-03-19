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
    V = (V/n) - (M*M) ;
    //V = n*V/(n-1) ;
    *mean = M ;
    *variance = V ;
}

/**
 * Calculates the normalized histogram of a given series of measurements.
 */
void histogram(double* data, int N_data, double* Hist, int N_intervalos, double* delta, double* Min, double* Max)
{
    //Doy un valor cualquiera al minimo y al maximo (pongo la estrellita porque min y max son punteros)
    *Min = data[0];
    *Max = data[0];

    for (int i = 0; i<N_data; i++){ //Calculo maximo y minimo
        if (data[i]<*Min)
            *Min = data[i];
        if(data[i]>*Max)
            *Max = data[i];
    }

    *delta = (*Max-*Min)/N_intervalos; //La cantidad de números que hay por cada caja

    for (int i =0; i<N_intervalos ;i++) //Inicializo el histograma a 0
        Hist[i] =0;

    int n;
    double c;
    //Hago que Hist sea la función de las "cajas" y cada vez que un número aparece en una caja lo meto ahi
    for (int i = 0; i<N_data ; i++){
        if (data[i] == *Max)
            n=N_intervalos-1; //si el valor es el máximo lo almaceno en la ultima caja
        else
            n = (data[i]-*Min)/(*delta);
            /*
        Divido la "posición" en la que aparece el valor respecto a cuantos valores caben por caja para ver en que caja esta
        Como n es entero se queda solo con la parte "entera" del numero que me dará la caja en la que esta
        (PERO SI EL VALOR ES MAXIMO n = max-min/(max-min/Nintervalos) = Nintervalos.
        COmo el array tiene  N_divisiones espacios, si va de 0 a N_divisiones se saldria de rango (tiene N_div+1 espacios)
            */
        Hist[n] = Hist[n] + 1;

    }
    //Normalizo el histograma
    for (int i=0; i<N_intervalos; i++){
        //Hist[i]= Hist[i]/(N_data);
        ///LA NORMALIZACIÓN ASÍ ESTA MAL PORQUE LO QUE TIENE QUE ESTAR NORMALIZADO ES EL AREA
        Hist[i]= Hist[i]/(N_data*(*delta));
    }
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

void print_analysis_histogram(double* energy, double* magnetization, Parameters parameters) {
    int n_bins = 20;
    double* hist = (double*)malloc(n_bins * sizeof(double));
    double delta, min, max;
    char filename[256];

    histogram(energy, parameters.n_measurements, hist, n_bins, &delta, &min, &max);
    sprintf(filename, "results/energy_histogram_L%d.txt", parameters.L);
    save_histogram(filename, hist, n_bins, delta, min);
  
    histogram(magnetization, parameters.n_measurements, hist, n_bins, &delta,  &min, &max);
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
        print_analysis_histogram(energy, magnetization, parameters);
    }

    // Release allocated memory
    free_lattice_and_measurements(&lattice, energy, magnetization, abs_magnetization);

    return 0;
}
#endif