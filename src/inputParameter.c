#include <stdio.h>

void read_file(double *transmission, double *recovery, double *incubation, double *probability_of_infection,
               int *duration_of_exposed, int *duration_of_infected) {
    printf("transmission probability\n");
    scanf(" %lf", transmission);

    printf("recovery rate\n");
    scanf (" %lf", recovery);

    printf("incubation rate\n");
    scanf(" %lf", incubation);

    printf("duration of exposed\n");
    scanf(" %d", duration_of_exposed);

    printf("duration of infected\n");
    scanf(" %d", duration_of_infected);
}

