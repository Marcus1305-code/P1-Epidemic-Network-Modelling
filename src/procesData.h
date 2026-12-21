#ifndef PROCES_DATA_H
#define PROCES_DATA_H
#include "personsArray.h"
#include "graphvizOutputFile.h"

void infection_probability(struct node *nodes, int n_node,
                                               double transmission_rate, double infected_probability[]);
void state_counter(int n_node, struct node *nodes, int *susceptible_count, int *exposed_count,
                    int *infection_count, int *recovered_count, int timet);
void simulate_day(double lambda, struct node *nodes, int n_node,
                          double transmission_rate, double infected_probability[], int incubation_rate, int recovery_rate, int duration);
int maxima_of_infected_individuals(int *day_count, int duration);
#endif