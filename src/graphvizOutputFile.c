#include <stdio.h>
#include "personsArray.h"

void test_input(FILE *f, struct node *node, int n_nodes, int time) {
    fprintf(f, "graph epidemic network day: %d {\n", time + 1);
    fprintf(f, "node[shape=circle, style=filled]\n");
    for (int i = 0; i < n_nodes; i++) {
        switch (node[i].state){
            case susceptible:
                fprintf(f, "%d[label= S, color=white]\n", node[i].node_id);
                break;
            case exposed:
                fprintf(f, "%d[label= E, color=orange]\n", node[i].node_id);
                break;
            case infected:
                fprintf(f, "%d[label = I, color=red]\n", node[i].node_id);
                break;
            case recovered:
                fprintf(f, "%d[label = R, color=green]\n", node[i].node_id);
                break;
        }
        for (int j = 0; j < node[i].degree; j++) {
            if (node[i].node_id < node[i].connection[j].node_id) {
                fprintf(f, "p%d -- p%d[label = weight: %d]\n", node[i].node_id, node[i].connection[j].node_id,
                node[i].connection[j].weight);
            }
        }
    }
    fprintf(f, "}");
    fclose(f);
}