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
    FILE *f;
f = fopen(filename, "w");
if (f ==NULL){
    printf("Error");
}
else{
    for (int i=0; i<n_bins; i++) //Printeo el histograma
        fprintf(f," %f  %f \n", (delta*i)+min+(delta/2),hist[i]); //Printeo dos datos para decirle a gnuplot que represente los valores del histograma en función de la x (el ancho de cada histograma)
}                                                                 //Le sumo delta/2 porque gnuplot para representar el valor que le paso es el del centro de la caja
fclose(f);
}