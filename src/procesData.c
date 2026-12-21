#include <stdio.h>
#include <stdlib.h>
#include <math.h>
#include <time.h>
#include "graphvizOutputFile.h"
#include "personsArray.h"
#include "inputParameter.h"

void infection_probability(struct node *nodes, int n_node,
                                               double transmission_rate, double infected_probability[]);
void state_counter(int n_node, struct node *nodes, int *susceptible_count, int *exposed_count,
                    int *infection_count, int *recovered_count, int timet);
void simulate_day(double lambda, struct node *nodes, int n_node,
                          double transmission_rate, double infected_probability[], int incubation_rate, int recovery_rate, int duration) {
    FILE *fpw = fopen("outputFiles/seir_model_data.txt", "w");
    if (fpw == NULL) {
        exit(1);
    }
    int susceptible_count[duration];
    int exposed_count[duration];
    int infection_count[duration];
    int recovered_count[duration];
    state_counter(n_node, nodes, susceptible_count, exposed_count, infection_count,
                recovered_count, 0);
    fprintf(fpw, " %d %d %d %d %d\n", 0, susceptible_count[0], exposed_count[0], infection_count[0], recovered_count[0]);
    FILE *fao = fopen("outputFiles/day_0.dot", "w");

    if (fao != NULL) {
        create_graphviz_input(fao, nodes, n_node, 0);
        fclose(fao);
    }

    for (int t = 1; t < duration; t++) {
        infection_probability(nodes, n_node, transmission_rate, infected_probability);

        for (int i = 0; i < n_node; i++) {
            int chance = (int)(infected_probability[i] * 100);
            int transmission_prob = rand() % 100 + 1;
            if (nodes[i].state == susceptible) {
                if (transmission_prob <= chance) {
                    nodes[i].state = exposed;
                    nodes[i].current_day = t;
                }
            }
        }

        for (int i = 0; i < n_node; i++) {
            if (nodes[i].state == exposed) {
                if (t - nodes[i].current_day >= incubation_rate) {
                    nodes[i].state = infected;
                    nodes[i].current_day = t;
                }
            }
        }

        for (int i = 0; i < n_node; i++) {
            if (nodes[i].state == infected) {
                if (t - nodes[i].current_day >= recovery_rate) {
                    nodes[i].state = recovered;
                }
            }
        }

        state_counter(n_node, nodes, susceptible_count, exposed_count, infection_count,
            recovered_count, t);
        fprintf(fpw, " %d %d %d %d %d\n", t, susceptible_count[t], exposed_count[t], infection_count[t], recovered_count[t]);
        char filename[30];
        sprintf(filename, "outputFiles/day_%d.dot", t);
        FILE *fa = fopen(filename, "w");
        if (fa != NULL) {
            create_graphviz_input(fa, nodes, n_node, t);
            fclose(fa);
        }
    }

    fclose(fpw);
}


void infection_probability(struct node *nodes, int n_node,
                                               double transmission_rate, double infected_probability[]) {
    double lambda = 0.0;
    double delta_t = 1.0;
    for (int i = 0; i < n_node; i++) {
        lambda = 0.0;
        for (int j = 0; j < nodes[i].degree; j++) {
            int test_state = nodes[nodes[i].edges[j].node_id - 1].state;
            if (test_state == infected) {
                lambda += nodes[i].edges[j].weight;
            }
            // undersøg hvor denne function skal være: infected_pro[i] = lambda * transmission_rate;
        }
        lambda *= transmission_rate;
        infected_probability[i] = 1.0 - exp(-lambda * delta_t);
    }
}

void state_counter(int n_node, struct node *nodes, int *susceptible_count, int *exposed_count,
                    int *infection_count, int *recovered_count, int timet) {
    int t = timet;
    susceptible_count[t] = 0;
    exposed_count[t] = 0;
    infection_count[t] = 0;
    recovered_count[t] = 0;
    //tæller alle spefice dage

    for (int i = 0; i < n_node; i++) {
        switch (nodes[i].state) {
            case susceptible:
                susceptible_count[t] += 1;
                break;
            case exposed:
                exposed_count[t] += 1;
                break;
            case infected:
                infection_count[t] += 1;
                break;
            case recovered:
                recovered_count[t] += 1;
                break;
        }
    }
}

int maxima_of_infected_individuals(int *day_count, int duration) {
    FILE *f = fopen("outputFiles/seir_model_data.txt", "r");
    int sus[duration];
    int exp[duration];
    int inf[duration];
    int rec[duration];
    int temp = 0;
    int day;
    for (int i = 0; i < duration; i++) {
        fscanf(f, "%d %d %d %d %d", &day, &sus[i], &exp[i], &inf[i], &rec[i]);
        if (inf[i] > temp) {
            temp = inf[i];
            *day_count = day;
        }
    }
    fclose(f);
    return temp;
}