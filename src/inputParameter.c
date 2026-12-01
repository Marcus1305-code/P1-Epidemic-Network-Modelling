#include <stdio.h>

void read_file(double *transmission, double *recovery, double *incubation, double *probability_of_infection) {
    printf("transmission probability\n");
    scanf(" %lf", transmission);

    printf("recovery rate\n");
    scanf ("%lf", recovery);

    printf("incubation rate\n");
    scanf("%lf", incubation);

}

