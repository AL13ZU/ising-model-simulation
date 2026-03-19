#include "ising.h"

/**
 * Saves the given spin configuration 's' to a file specified by 'filename'.
 * The configuration is saved in a human-readable format, with each spin value
 * separated by a space and each row of the lattice on a new line.
 */
void save_configuration(const char* filename, char* s, int L) { //A FUTURO:  ESTO GENERA LA CONFIGURACIÓN AL REVÉS, ES DECIR LA FILA DE ARRIBA REPRESENTADAD EN EL DIBUJO ES LA FILA DE ABAJO EN EL .TXT
    FILE *f;
    f = fopen(filename, "w"); //Creo el archivo
    if (f == NULL){
        printf("Error");
    }
    else{
        int n= 0; //Controla el array 
        for (int i =0; i < L; i++){
            for (int j = 0; j<L;j++){
                fprintf(f,"%d  ",s[n]); //Printeo el estado de la partícula n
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