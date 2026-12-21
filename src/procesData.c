#include <stdio.h>
#include <stdlib.h>
#include <math.h>
#include <time.h>
#include "graphvizOutputFile.h"
#include "personsArray.h"
#include "inputParameter.h"

void calc_of_probability_of_getting_infectious(struct node *nodes, int number_of_people,
                                               double transmission_rate, double infected_pro[]);
void calc_for_states(int number_of_people, struct node *nodes, int *susceptible_count, int *exposed_count,
                    int *infection_count, int *recovered_count, int timet);
void calc_of_prediction(double lambda, struct node *nodes, int number_of_people,
                          double transmission_rate, double infected_pro[], int incubation_rate, int recovery_rate, int duration) {
    FILE *fpw = fopen("outputFiles/chatgpt_data.txt", "w");
    if (fpw == NULL) {
        exit(1);
    }
    int susceptible_count[duration];
    int exposed_count[duration];
    int infection_count[duration];
    int recovered_count[duration];
    calc_for_states(number_of_people, nodes, susceptible_count, exposed_count, infection_count,
                recovered_count, 0);
    fprintf(fpw, " %d %d %d %d %d\n", 0, susceptible_count[0], exposed_count[0], infection_count[0], recovered_count[0]);
    FILE *fao = fopen("outputFiles/day_0.dot", "w");

    if (fao != NULL) {
        test_input(fao, nodes, number_of_people, 0);
        fclose(fao);
    }

    for (int t = 1; t < duration; t++) {
        calc_of_probability_of_getting_infectious(nodes, number_of_people, transmission_rate, infected_pro);

        for (int i = 0; i < number_of_people; i++) {
            int chance = (int)(infected_pro[i] * 100);
            int transmission_prob = rand() % 100 + 1;
            if (nodes[i].state == susceptible) {
                if (transmission_prob <= chance) {
                    nodes[i].state = exposed;
                    nodes[i].current_day = t;
                }
            }
        }

        for (int i = 0; i < number_of_people; i++) {
            if (nodes[i].state == exposed) {
                if (t - nodes[i].current_day >= incubation_rate) {
                    nodes[i].state = infected;
                    nodes[i].current_day = t;
                }
            }
        }

        for (int i = 0; i < number_of_people; i++) {
            if (nodes[i].state == infected) {
                if (t - nodes[i].current_day >= recovery_rate) {
                    nodes[i].state = recovered;
                }
            }
        }

        calc_for_states(number_of_people, nodes, susceptible_count, exposed_count, infection_count,
            recovered_count, t);
        fprintf(fpw, " %d %d %d %d %d\n", t, susceptible_count[t], exposed_count[t], infection_count[t], recovered_count[t]);
        char filename[30];
        sprintf(filename, "outputFiles/day_%d.dot", t);
        FILE *fa = fopen(filename, "w");
        if (fa != NULL) {
            test_input(fa, nodes, number_of_people, t);
            fclose(fa);
        }
    }

    fclose(fpw);
}


void calc_of_probability_of_getting_infectious(struct node *nodes, int number_of_people,
                                               double transmission_rate, double infected_pro[]) {
    double lambda = 0.0;
    double delta_t = 1.0;
    for (int i = 0; i < number_of_people; i++) {
        lambda = 0.0;
        for (int j = 0; j < nodes[i].degree; j++) {
            int test_state = nodes[nodes[i].connection[j].node_id - 1].state;
            if (test_state == infected) {
                lambda += nodes[i].connection[j].weight;
            }
            // undersøg hvor denne function skal være: infected_pro[i] = lambda * transmission_rate;
        }
        lambda *= transmission_rate;
        infected_pro[i] = 1.0 - exp(-lambda * delta_t);
    }
}

void calc_for_states(int number_of_people, struct node *nodes, int *susceptible_count, int *exposed_count,
                    int *infection_count, int *recovered_count, int timet) {
    int t = timet;
    susceptible_count[t] = 0;
    exposed_count[t] = 0;
    infection_count[t] = 0;
    recovered_count[t] = 0;
    //tæller alle spefice dage

    for (int i = 0; i < number_of_people; i++) {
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
    FILE *f = fopen("outputFiles/chatgpt_data.txt", "r");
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