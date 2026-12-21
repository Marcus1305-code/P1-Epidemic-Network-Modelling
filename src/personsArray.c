#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#define max_length 30
#include "personsArray.h"


void add_connection(struct node *nodes, int node1, int node2, int weight);

struct node *scv_scan(FILE *f, int n_node, int n_edges) {

    struct node *nodes = malloc(sizeof(struct node) * n_node);
    if (nodes == NULL) {
        exit(1);
    }

    for (int i = 0; i < n_node; i++) {
        nodes[i].node_id = i + 1;
        nodes[i].degree = 0;
        nodes[i].strength = 0;
        nodes[i].state = susceptible;
        nodes[i].current_day = 0;
        nodes[i].connection = malloc(sizeof(struct connection) * 10);
        if (nodes[i].connection == NULL) {
            for (int j = 0; j < i; j++) {
                free(nodes[j].connection);
            }
            free(nodes);
            fclose(f);
            exit(1);
        }

    }

    char buffer[50];
    fgets(buffer, sizeof(buffer), f);
    int id;
    char line[1024];
    fgets(line, sizeof(line), f);

    char *token = strtok(line, ",");

    int specific_id;
    int infection_chance_id;

    if (strcmp(line, "\n") == 0) {
        printf("type if you want infected specific id or random with 1 for specific value and 0 for random\n");
        scanf(" %d", &specific_id);
        if (specific_id == 0) {
            printf("select range of random numbers\n");
            int range;
            scanf(" %d", &range);
            if (range < 1 || range > n_node) {
                printf("input out of range\n");
                exit(2);
            }
            int i = 0;
            while (i < range) {
                infection_chance_id = rand() % n_node + 1;
                if (nodes[infection_chance_id - 1].state != infected) {
                    nodes[infection_chance_id - 1].state = infected;
                    i++;
                }
            }
        } else {
            int index = 0;
            int employee_id;
            do {
                scanf("%d", &employee_id);
                if (employee_id == 0) {
                    index = 1;
                } else if (employee_id >= 1 && employee_id <= n_node) {
                    nodes[employee_id - 1].state = infected;
                }
                printf("for exit set employee id to 0\n");
            } while (index != 1);
        }
    }

    while (token != NULL) {
        if (sscanf(token, "%d", &id) == 1) {
            if (id >= 1 && id <= n_node) {
                nodes[id - 1].state = infected;
            }
        }


        token = strtok(NULL, ",");

    }
    fgets(line, sizeof(line), f);


    fgets(buffer, sizeof(buffer), f);

    int node1, node2, weight;
    struct edge *edge;

    // overvej at fjerne det
    for (int i = 0; i < n_edges; i++) {
        fscanf(f, "%d,%d,%d", &node1, &node2, &weight);
        add_connection(nodes, node1, node2, weight);
    }
    fclose(f);

    return nodes;
}

void add_connection(struct node *nodes, int node1, int node2, int weight) {
    int a = node1 - 1;
    int b = node2 - 1;

    int i = nodes[a].degree;


    nodes[a].connection[i].node_id = node2;
    nodes[a].connection[i].weight = weight;
    nodes[a].degree++;
    nodes[a].strength += weight;

    i = nodes[b].degree;

    nodes[b].connection[i].node_id = node1;
    nodes[b].connection[i].weight = weight;
    nodes[b].degree++;
    nodes[b].strength += weight;
}