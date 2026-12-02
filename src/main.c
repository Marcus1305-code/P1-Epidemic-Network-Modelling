#include <stdio.h>
#include <stdlib.h>
#include "fileReader.h"
#include "graphvizOutputFile.h"
#include "inputParameter.h"
#include "personsArray.h"
#include "preventiveMeasure.h"
#include "procesData.h"

int main() {
    double transmission_rate, recovery_rate, incubation_rate;
    int number_of_edges, duration_of_exposed, duration_of_infected;
    double lambda = 0;
    read_file(&transmission_rate, &recovery_rate, &incubation_rate);
    int n_node, n_edges;
    // her er det csv filer som skal køres igennem
    FILE *f = fopen("network_07_25nodes.csv", "r");
    if (f == NULL) {
        exit(1);
    }
    fscanf(f, "[nodes]\n");
    fscanf(f, "%d, %d\n", &n_node, &n_edges);
    struct node *node = scv_scan(f, n_node, n_edges);

    double infected_pro[n_node];
    calc_of_prediction(lambda, node, n_node, transmission_rate, infected_pro, incubation_rate, recovery_rate);




    for (int i = 0; i < n_node; i++) {
        free(node[i].connection);
    }
    free(node);
    return 0;
}