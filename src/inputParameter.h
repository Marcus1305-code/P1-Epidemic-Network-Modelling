#ifndef INPUT_PARAMETER_H
#define INPUT_PARAMETER_H
void read_file(double *transmission_rate, double *recovery_rate, double *incubation_rate);
void scan_program_config(FILE *fa, double *transmission_rate, double *recovery_rate, double *incubation_rate, int *duration);
#endif