#ifndef GRAPHVIZ_OUTPUT_FILE_H
#define GRAPHVIZ_OUTPUT_FILE_H
#include "personsArray.h"
void create_graphviz_input(FILE *f, struct node *nodes, int n_nodes, int time);
#endif