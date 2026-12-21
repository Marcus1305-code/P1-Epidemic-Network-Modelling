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

    FILE *fa = fopen("inputFiles/program_config_file1.txt", "r");
    if (fa == NULL) {
        exit(1);
    }
    scan_program_config(fa, &transmission_rate, &recovery_rate, &incubation_rate, &duration);

    //printf("duration of the prediction\n");
    //scanf(" %d", &duration);
    //inputFiles/with_initial_infected/network_10_200nodes.csv
    FILE *f = fopen("inputFiles/with_initial_infected/network_02_35nodes.csv", "r");
    if (f == NULL) {
        exit(1);
    }
    char buffer[50];
    fgets(buffer, sizeof(buffer), f);
    fscanf(f, "%d, %d\n", &n_node, &n_edges);
    struct node *nodes = scv_scan(f, n_node, n_edges);

    double infected_probability[n_node];

    simulate_day(lambda, nodes, n_node, transmission_rate, infected_probability, incubation_rate, recovery_rate, duration);
    int day_count;
    int max = maxima_of_infected_individuals(&day_count, duration);

    printf("maxima of infected individuals: %d in %d days\n", max, day_count);

    //skal nok gøres sådan det kan køres på alles pc'er
    int result = system("\"C:\\Program Files\\gnuplot\\bin\\gnuplot.exe\" outputFiles/plot_seir.gp");
    if (result == 0) {
        system("start outputFiles/seir-model.png");
    }
    char command[256];
    char input_file[50];
    char output_file[50];
    for (int i = 0; i < duration; i++) {
        snprintf(input_file, sizeof(input_file), "outputFiles/day_%d.dot", i);
        snprintf(output_file, sizeof(output_file), "outputFiles/day_%02d.png", i);

        snprintf(command, sizeof(command),
         "\"C:\\Program Files\\Graphviz\\bin\\dot.exe\" -Tpng %s -o %s",
         input_file, output_file);
        system(command);
    }

    system("\"C:\\Program Files\\ImageMagick-7.1.2-Q16-HDRI\\magick.exe\" -delay 200 -loop 0 outputFiles/day_*.png outputFiles/epidemic.gif");
    system("start outputFiles/epidemic.gif");

    printf("preventive measure? [yes/no]\n");
    char prev[50];
    scanf(" %s", prev);

    if (strcmp(prev, "yes") == 0) {
        FILE *fa1 = fopen("inputFiles/program_config_file1.txt", "r");
        if (fa1 == NULL) {
            exit(1);
        }
        scan_program_config(fa1, &transmission_rate, &recovery_rate, &incubation_rate, &duration);

        //printf("duration of the prediction\n");
        //scanf(" %d", &duration);

        FILE *f1 = fopen("inputFiles/with_initial_infected/network_02_35nodes.csv", "r");
        if (f1 == NULL) {
            exit(1);
        }
        char buffer1[50];
        fgets(buffer1, sizeof(buffer1), f1);
        fscanf(f1, "%d, %d\n", &n_node, &n_edges);
        struct node *nodes1 = scv_scan(f1, n_node, n_edges);

        double infected_probability1[n_node];
        read_if_preventive_measures_are_used(&facemask, &distance, nodes1, n_node, &transmission_rate);
        simulate_day(lambda, nodes1, n_node, transmission_rate, infected_probability1, incubation_rate, recovery_rate, duration);
        int day_count1;
        int max1 = maxima_of_infected_individuals(&day_count1, duration);

        printf("maxima of infected individuals: %d in %d days\n", max1, day_count1);

        //vi skal lige undersøge lidt mere omkring hvorfor der er godt
        int result1 = system("\"C:\\Program Files\\gnuplot\\bin\\gnuplot.exe\" outputFiles/plot_seir.gp");
        if (result1 == 0) {
            system("start outputFiles/seir-model.png");
        }
        char command1[256];
        char input_file1[50];
        char output_file1[50];
        for (int i = 0; i < duration; i++) {
            snprintf(input_file1, sizeof(input_file1), "outputFiles/day_%d.dot", i);
            snprintf(output_file1, sizeof(output_file1), "outputFiles/day_%02d.png", i);

            snprintf(command1, sizeof(command1),
             "\"C:\\Program Files\\Graphviz\\bin\\dot.exe\" -Tpng %s -o %s",
             input_file1, output_file1);
            system(command1);
        }

        system("\"C:\\Program Files\\ImageMagick-7.1.2-Q16-HDRI\\magick.exe\" -delay 200 -loop 0 outputFiles/day_*.png outputFiles/epidemic.gif");
        system("start outputFiles/epidemic.gif");

        for (int i = 0; i < n_node; i++) {
            free(nodes1[i].edges);
        }
        free(nodes1);
        fclose(f1);
        fclose(fa1);
    }
    for (int i = 0; i < n_node; i++) {
        free(nodes[i].edges);
    }
    free(nodes);
    fclose(f);
    fclose(fa);


    return 0;
}