#ifndef PERSONS_ARRAY_H
#define PERSONS_ARRAY_H

#define max_length 30

enum seir {
    susceptible,
    exposed,
    infected,
    recovered
};

struct node {
    int node_id;
    enum seir state;
    struct edge *edges;
    int degree;
    int strength;
    int current_day;
};





struct edge {
    int node_id;
    int weight;
};

struct node *scv_scan(FILE *f, int n_node, int n_edges);


#endif