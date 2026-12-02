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
    struct connection *connection;
    int degree;
    int strength;
    int current_day;
};
struct edge {
    int node1;
    int node2;
    int weight;
};
struct connection {
    int node_id;
    int weight;
};

struct node *scv_scan(FILE *f, int n_node, int n_edges);


#endif