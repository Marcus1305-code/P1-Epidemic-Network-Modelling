#include <stdio.h>

void read_file(double *transmission_rate, double *recovery_rate, double *incubation_rate) {
    printf("transmission probability\n");
    scanf(" %lf", transmission_rate);

    printf("recovery rate\n");
    scanf (" %lf", recovery_rate);

    printf("incubation rate\n");
    scanf(" %lf", incubation_rate);

}

void scan_program_config(FILE *fa, double *transmission_rate, double *recovery_rate, double *incubation_rate, int *duration) {
    char buffer[50];
    fgets(buffer, sizeof(buffer), fa);
    fscanf(fa, "%lf\n", transmission_rate);
    fgets(buffer, sizeof(buffer), fa);
    fscanf(fa, "%lf\n", recovery_rate);
    fgets(buffer, sizeof(buffer), fa);
    fscanf(fa, "%lf\n", incubation_rate);
    fgets(buffer, sizeof(buffer), fa);
    fscanf(fa, "%d\n", duration);
    fclose(fa);
}
