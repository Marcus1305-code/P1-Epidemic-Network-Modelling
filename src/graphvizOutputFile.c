#include <stdio.h>
#include "personsArray.h"

void test_input(FILE *f, struct node *nodes, int n_nodes, int time) {
    fprintf(f, "graph epidemic_network_day_%d {\n", time + 1);
    fprintf(f,
    "    graph [\n"
    "        layout=sfdp,\n"
    "        overlap=scale,\n"
    "        splines=true,\n"
    "        outputorder=edgesfirst,\n"
    "        bgcolor=\"white\",\n"
    "        K=2,\n"
    "        repulsiveforce=0.8\n"
    "    ];\n"
    "\n"
    "    node [\n"
    "        shape=circle,\n"
    "        style=filled,\n"
    "        fixedsize=true,\n"
    "        width=0.45,\n"
    "        height=0.45,\n"
    "        fontname=\"Arial\",\n"
    "        fontsize=10\n"
    "    ];\n"
    "\n"
    "    edge [\n"
    "        fontname=\"Arial\",\n"
    "        fontsize=8,\n"
    "        fontcolor=\"#526675\",\n"
    "        color=\"#9BAFBC\"\n"
    "    ];\n"
);
    for (int i = 0; i < n_nodes; i++) {
        switch (nodes[i].state){
            case susceptible:
                fprintf(f, "p%d[label= S, color=blue]\n", nodes[i].node_id);
                break;
            case exposed:
                fprintf(f, "p%d[label= E, color=orange]\n", nodes[i].node_id);
                break;
            case infected:
                fprintf(f, "p%d[label = I, color=red]\n", nodes[i].node_id);
                break;
            case recovered:
                fprintf(f, "p%d[label = R, color=green]\n", nodes[i].node_id);
                break;
        }
    }
    for (int i = 0; i < n_nodes; i++) {
        for (int j = 0; j < nodes[i].degree; j++) {
            if (nodes[i].node_id < nodes[i].connection[j].node_id) {
                fprintf(f, "p%d -- p%d[xlabel = \"%d\"]\n", nodes[i].node_id, nodes[i].connection[j].node_id,
                nodes[i].connection[j].weight);
            }
        }
    }
    fprintf(f, "}");
    fclose(f);
}