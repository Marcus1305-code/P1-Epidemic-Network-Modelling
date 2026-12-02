#include <stdio.h>
#include <stdlib.h>
#include "fileReader.h"
#include "graphvizOutputFile.h"
#include "inputParameter.h"
#include "personsArray.h"
#include "preventiveMeasure.h"
#include "procesData.h"

int main() {
    double transmission, recovery, incubation, probability_of_infection;
    int number_of_edges, duration_of_exposed, duration_of_infected;

    read_file(&transmission, &recovery, &incubation, &probability_of_infection,
               &duration_of_exposed, &duration_of_infected);

    int n_node, n_edges;
    // her er det csv filer som skal køres igennem
    struct node *node = scv_scan(&n_node, &n_edges);
    double infected_pro[n_node];
    calc_of_prediction(0, node, n_node, transmission, infected_pro);




    for (int i = 0; i < n_node; i++) {
        free(node[i].connection);
    }
    free(node);
    return 0;
}