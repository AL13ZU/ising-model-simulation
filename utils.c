#include "ising.h"

/**
 * Generates a random configuration of spins for the Ising model.
 * Each spin can be either +1 or -1, and the configuration is stored in the array 's'.
 */
void generate_random_configuration(char *s, int L) {
    for (int i=0; i<L*L;i++)
        s[i] = (rand() % 2) * 2 - 1;
}

/**
 * Generates an all-up configuration of spins for the Ising model.
 */
void generate_all_up_configuration(char *s, int L) {
    int size = L*L;                     //Calculo la longitud del array
    for (int i = 0; i<size; i++){
        s[i] = 1;                       //Les doy el valor 1 (spin "up")
    }
}

/**
 * Generates an all-down configuration of spins for the Ising model.
 */
void generate_all_down_configuration(char *s, int L) {
    int size = L*L;                     //Calculo la longitud del array
    for (int i = 0; i<size; i++){
        s[i] = -1;                       //Les doy el valor -1 (spin "down")
    }
}

/**
 * Generates a chessboard configuration of spins for the Ising model.
 * Spins alternate between +1 and -1 in a checkerboard pattern.
 */
void generate_chess_board_configuration(char *s, int L) {
    int size = L*L ;
    for(int i=0; i<size; i++){
        s[i]=(-1)^(i) ; //va alternando el signo
    }
}

/**
 * Generates a configuration of spins based on the specified configuration flag in the Parameters struct.
 * The generated configuration is stored in the array 's'.
 */
void generate_configuration(Parameters* parameters, char *s) {
    //0->random
    //1->todo +1
    //2->todo -1
    //3->ajedrez
    if(parameters->configuration_flag==0) generate_random_configuration(&s,parameters->L);
    else{
        if(parameters->configuration_flag==1) generate_all_up_configuration(&s,parameters->L);
        else{
            if(parameters->configuration_flag==2) generate_all_down_configuration(&s,parameters->L);
            else{
                if(parameters->configuration_flag==3) generate_chess_board_configuration(&s,parameters->L);
            }
        }
    }
}

#ifdef DEBUG_UTILS
void print_debug_utils(Parameters parameters, Lattice lattice) {
    printf("Debugging utils.c...\n");

    printf("Generated Configuration:\n\n");
    for (int i = 0; i < parameters.L; i++) {
        for (int j = 0; j < parameters.L; j++) {
            printf("%2d ", lattice.s[i * parameters.L + j]);
        }
        printf("\n");
    }
    printf("\nFinished generating configuration.\n\n\n");
}

int main() {
    // Declare and initialize parameters and lattice
    Parameters parameters = { .L = 4, .seed = 42, .configuration_flag = 0 };
    Lattice lattice;

    ini_ran(parameters.seed);
    initialize_lattice_and_measurements(parameters, &lattice, NULL, NULL, NULL);

    // Generate the configuration based on the parameters
    generate_configuration(&parameters, lattice.s);
    
    // Print the generated configuration for debugging purposes
    print_debug_utils(parameters, lattice);    
    save_configuration("results/test_configuration.txt", lattice.s, parameters.L);

    // Release allocated memory
    free_lattice_and_measurements(&lattice, NULL, NULL, NULL);

    return 0;
}
#endif