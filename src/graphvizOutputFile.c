#include <stdio.h>
#include "personsArray.h"
//vi skal ha en string med en farve navn
//struct farve
//struct navn
//struct osv.

void test_input(FILE *f, struct person *persons, int size) {
    fprintf(f, "graph epidemic network {\n");
    fprintf(f, "node[shape=circle]\n");
    for (int i = 0; i < size; i++) {
        fprintf(f, "%s -- %s[penwidth=%d label=%s color=%d]\n", persons[i].name, persons[i].name2,
            persons[i].degree, persons[i].state, persons[i].state);
    }
    fprintf(f, "}");

}