#include <stdio.h>
#include "personsArray.h"
//vi skal ha en string med en farve navn
//struct farve
//struct navn
//struct osv.

void test_input(FILE *f, struct node *node, int size) {
    fprintf(f, "graph epidemic network {\n");
    fprintf(f, "node[shape=circle]\n");
    for (int i = 0; i < size; i++) {
        fprintf(f, "%s -- %s[penwidth=%d label=%s color=%d]\n", node[i].node_id, node[i].connection[i].node_id,
            node[i].connection->weight, node[i].state, node[]);
    }
    fprintf(f, "}");

}