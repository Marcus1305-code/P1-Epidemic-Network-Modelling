#include <stdio.h>

void read_file(double *transmission_rate, double *recovery_rate, double *incubation_rate) {
    printf("transmission probability\n");
    scanf(" %lf", transmission_rate);

    printf("recovery rate\n");
    scanf (" %lf", recovery_rate);

    printf("incubation rate\n");
    scanf(" %lf", incubation_rate);

}

