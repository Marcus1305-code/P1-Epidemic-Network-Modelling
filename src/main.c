#include <stdio.h>
#include <stdlib.h>
#include <time.h>
#include "fileReader.h"
#include "graphvizOutputFile.h"
#include "inputParameter.h"
#include "personsArray.h"
#include "preventiveMeasure.h"
#include "procesData.h"

int main() {
    srand((unsigned int)time(NULL));
    double transmission_rate, recovery_rate, incubation_rate, facemask, distance;
    double lambda = 0;
    int duration = 0, n_node, n_edges;
    //read_file(&transmission_rate, &recovery_rate, &incubation_rate);
    FILE *fa = fopen("program_config_file1.txt", "r");
    if (fa == NULL) {
        exit(1);
    }
    scan_program_config(fa, &transmission_rate, &recovery_rate, &incubation_rate, &duration);

    //printf("duration of the prediction\n");
    //scanf(" %d", &duration);

    FILE *f = fopen("network_10_50nodes.csv", "r");
    if (f == NULL) {
        exit(1);
    }
    char buffer[50];
    fgets(buffer, sizeof(buffer), f);
    fscanf(f, "%d, %d\n", &n_node, &n_edges);
    struct node *node = scv_scan(f, n_node, n_edges);

    read_if_preventive_measures_are_used(&facemask, &distance, node, n_node, &transmission_rate);

    double infected_pro[n_node];
    //skal køre calc_state en gang inden loopet
    //skal også send duration med ind vino`?
    calc_of_prediction(lambda, node, n_node, transmission_rate, infected_pro, incubation_rate, recovery_rate, duration);
    int day_count;
    int max = maxima_of_infected_individuals(&day_count, duration);
    //overvej også at få hvilken dag som der er flest infected med så den siger d.x infected.x
    printf("maxima of infected individuals: %d in %d days\n", max, day_count);

    //skal nok gøres sådan det kan køres på alles pc'er
    int result = system("\"C:\\Program Files\\gnuplot\\bin\\gnuplot.exe\" plot_seir.gp");
    if (result == 0) {
        system("start seir-model.png");
    }

    /*preventive measures skal komme ind her ved ikke hvordan vi vil have det
     *tænker også på at lave en ordenlig structur på tingede med fil opsætning
    */
    //undersøg png til gif
    //undersøg graphing in C til display af seir /chatgpt_data
    for (int i = 0; i < n_node; i++) {
        free(node[i].connection);
    }
    free(node);
    return 0;
}