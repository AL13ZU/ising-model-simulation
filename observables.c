#include "ising.h"

/**
 * Builds the direction vectors for the lattice, which are used to determine 
 * the neighboring spins in the x and y directions.
 */
void build_direction_vectors(int *xp, int *yp, int *xm, int *ym, int L) {

    //Creo el bucle para asignar los valores que hay que sumar para moverse arriba y a la derecha
    for ( int i = 0; i< (L-1); i++){ //No llega hasta L porque el ultimo índice de la "fila" o de la columna tiene que ser distinto para cumplir periodicidad
        xp[i] = 1; //Moverse a la derecha
        yp[i] = L; //Moverse hacia arriba
    }
    xp[L-1] = (-1)*(L-1); //Si es el ultimo de la fila para ir al siguiente voy al primero de la fila
    yp[L-1] = (-1)*L*(L-1); //Si es el ultimo de la columna voy al principio

    //Creo el bucle para los valores que van abajo y a la izquierda
    for(int i = 1; i<L; i++){ //Empieza en 1 porque el ultimo de cada fila y columna es el que se comporta distinto para cumplir condiciones periódicas
        xm[i]= -1; //Moverse izquierda
        ym[i] = -L; //Moverse abajo
    }
    xm[0]= L-1; //Si es el primero de la fila me muevo al último
    ym[0] = L*(L-1); //Si es el primero de la columna se mueve al último
}

/**
 * Calculates the energy of a given spin configuration 's' on the lattice using
 * the equation in section 9.2.2.
 */
double calculate_energy(char* s, int* xp, int* yp, int L) {

    double energia = 0;
    int n = 0; //Guarda la posicion de la particula de la cual calculo la energía en cada iteración del bucle

    for(int y = 0; y<L; y++){ // Bucle para recorrer los valores de yp
        for(int x = 0; x<L; x++){ //Bucle para recorrer los valores de xp
            energia += s[n]*(s[n+xp[x]]+s[n+yp[y]]); //Multiplico todos los spins por el de su derecha e izquierda
            n++;
        }
    }
    return energia;
    //return energia (2*L*L)
}

/**
 * Calculates the magnetization of a given spin configuration 's' on the lattice 
 * using equation 9.2.
 */
double calculate_magnetization(char* s, int L) {
    int size = L*L;                 // Calculo el tamaño del array
    double m = 0;                      // magnetización
    for (int i = 0; i<size; i++){
        m = m + s[i];               // calculo la magnetización como la suma de spines
    }
    m /= L*L;
    return m;
}

#ifdef DEBUG_OBSERVABLES
void print_debug_observables(Parameters parameters, Lattice lattice, double energy, double magnetization) {
    printf("Debugging observables.c...\n");

    printf("For the configuration:\n");
    for (int i = 0; i < parameters.L; i++) {
        for (int j = 0; j < parameters.L; j++) {
            printf("%2d ", lattice.s[i * parameters.L + j]);
        }
        printf("\n");
    }
    printf("\nEnergy: %f\n", energy);
    printf("Magnetization: %f\n", magnetization);
    printf("\nFinished calculating observables.\n\n\n");

}

int main() {
    // Declare and initialize parameters and lattice
    Parameters parameters = { .L = 4, .seed = 42, .configuration_flag = 0 };
    Lattice lattice;

    double energy, magnetization;

    ini_ran(parameters.seed);
    initialize_lattice_and_measurements(parameters, &lattice, NULL, NULL, NULL);

    // Generate the configuration based on the parameters
    generate_configuration(&parameters, lattice.s);
    build_direction_vectors(lattice.xp, lattice.yp, lattice.xm, lattice.ym, lattice.L);

    // Calculate and print the energy and magnetization of the configuration
    energy = calculate_energy(lattice.s, lattice.xp, lattice.yp, lattice.L);
    magnetization = calculate_magnetization(lattice.s, lattice.L);

    // Print the calculated observables for debugging purposes
    print_debug_observables(parameters, lattice, energy, magnetization);

    // Release allocated memory
    free_lattice_and_measurements(&lattice, NULL, NULL, NULL);


    return 0;
}
#endif