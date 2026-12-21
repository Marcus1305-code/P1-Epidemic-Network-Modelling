#ifndef PROCES_DATA_H
#define PROCES_DATA_H
#include "personsArray.h"
#include "graphvizOutputFile.h"

void calc_of_probability_of_getting_infectious(struct node *nodes, int number_of_people,
                                               double transmission_rate, double infected_pro[]);
void calc_for_states(int number_of_people, struct node *nodes, int *susceptible_count, int *exposed_count,
                    int *infection_count, int *recovered_count, int timet);
void calc_of_prediction(double lambda, struct node *nodes, int number_of_people,
                          double transmission_rate, double infected_pro[], int incubation_rate, int recovery_rate, int duration);
int maxima_of_infected_individuals(int *day_count, int duration);
#endif