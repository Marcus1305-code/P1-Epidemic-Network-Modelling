#include <stdio.h>
#include <stdlib.h>
#include <string.h>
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

    double infected_pro[n_node];
    //read_if_preventive_measures_are_used(&facemask, &distance, node, n_node, &transmission_rate);
    calc_of_prediction(lambda, node, n_node, transmission_rate, infected_pro, incubation_rate, recovery_rate, duration);
    int day_count;
    int max = maxima_of_infected_individuals(&day_count, duration);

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



    printf("preventive measure? [yes/no]\n");
    char prev[50];
    scanf(" %s", prev);

    if (strcmp(prev, "yes") == 0) {
        FILE *fa1 = fopen("program_config_file1.txt", "r");
        if (fa1 == NULL) {
            exit(1);
        }
        scan_program_config(fa1, &transmission_rate, &recovery_rate, &incubation_rate, &duration);

        //printf("duration of the prediction\n");
        //scanf(" %d", &duration);

        FILE *f1 = fopen("network_10_50nodes.csv", "r");
        if (f1 == NULL) {
            exit(1);
        }
        char buffer1[50];
        fgets(buffer1, sizeof(buffer1), f1);
        fscanf(f1, "%d, %d\n", &n_node, &n_edges);
        struct node *node1 = scv_scan(f1, n_node, n_edges);

        double infected_pro1[n_node];
        read_if_preventive_measures_are_used(&facemask, &distance, node1, n_node, &transmission_rate);
        calc_of_prediction(lambda, node1, n_node, transmission_rate, infected_pro1, incubation_rate, recovery_rate, duration);
        int day_count1;
        int max1 = maxima_of_infected_individuals(&day_count1, duration);

        printf("maxima of infected individuals: %d in %d days\n", max1, day_count1);

        //skal nok gøres sådan det kan køres på alles pc'er
        int result1 = system("\"C:\\Program Files\\gnuplot\\bin\\gnuplot.exe\" plot_seir.gp");
        if (result1 == 0) {
            system("start seir-model.png");
        }
        for (int i = 0; i < n_node; i++) {
            free(node1[i].connection);
        }
        free(node1);
        fclose(f1);
        fclose(fa1);
    }
    for (int i = 0; i < n_node; i++) {
        free(node[i].connection);
    }
    free(node);
    fclose(f);
    fclose(fa);


    return 0;
}