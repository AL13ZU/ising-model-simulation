#include "ising.h"

/**
 * Saves the given spin configuration 's' to a file specified by 'filename'.
 * The configuration is saved in a human-readable format, with each spin value
 * separated by a space and each row of the lattice on a new line.
 */
void save_configuration(const char* filename, char* s, int L) {
    FILE *f;
    f = fopen(filename, "wb"); //Creo el archivo
    if (f == NULL){
        printf("Error");
        exit;
    }
    else{
        int n= 0; //Controla el array 
        for (int i =0; i < L; i++){
            for (int j = 0; j<L;j++){
                fprintf(f,"%s  ",s[n]); //Printeo el estado de la partícula n
                n++; 
            }
            fprintf(f, "\n"); //Cada vez que acaba una fila salto de línea
        }
    }
}

/**
 * Saves a histogram of the given data to a file specified by 'filename'.
 */
void save_histogram(const char* filename, double* hist, int n_bins, double delta, double min) {
}