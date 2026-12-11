#include <stdio.h>
#include <stdlib.h>
#include <string.h>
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

void add_connection(struct node *node, int node1, int node2, int weight);

struct node *scv_scan(FILE *f, int n_node, int n_edges) {

    struct node *node = malloc(sizeof(struct node) * n_node);
    if (node == NULL) {
        exit(1);
    }

    for (int i = 0; i < n_node; i++) {
        node[i].node_id = i + 1;
        node[i].degree = 0;
        node[i].strength = 0;
        node[i].state = susceptible;
        node[i].current_day = 0;
        node[i].connection = malloc(sizeof(struct connection) * 10);
        if (node[i].connection == NULL) {
            for (int j = 0; j < i; j++) {
                free(node[j].connection);
            }
            free(node);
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

    if (token == NULL) {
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
                if (node[infection_chance_id - 1].state != infected) {
                    node[infection_chance_id - 1].state = infected;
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
                    node[employee_id - 1].state = infected;
                }
                printf("for exit set employee id to 0\n");
            } while (index != 1);
        }
    }

    while (token != NULL) {
        if (sscanf(token, "%d", &id) == 1) {
            if (id >= 1 && id <= n_node) {
                node[id - 1].state = infected;
            }
        }


        token = strtok(NULL, ",");

    }
    fgets(line, sizeof(line), f);


    fgets(buffer, sizeof(buffer), f);

    int node1, node2, weight;
    struct edge *edge; //= malloc(sizeof(struct edge) * n_edges);
   /* if (edge == NULL) {
        for (int i = 0; i < n_node; i++) {
            free(node[i].connection);
        }
        free(node);
        fclose(f);
        exit(1);
    }
*/

    // overvej at fjerne det
    for (int i = 0; i < n_edges; i++) {
        fscanf(f, "%d,%d,%d", &node1, &node2, &weight);
       // edge[i].node1 = node1;
        //edge[i].node2 = node2;
        //edge[i].weight = weight;

        add_connection(node, node1, node2, weight);

    }
    fclose(f);
    //free(edge);
    return node;
}

void add_connection(struct node *node, int node1, int node2, int weight) {
    int a = node1 - 1;
    int b = node2 - 1;

    int i = node[a].degree;


    node[a].connection[i].node_id = node2;
    node[a].connection[i].weight = weight;
    node[a].degree++;
    node[a].strength += weight;

    i = node[b].degree;

    node[b].connection[i].node_id = node1;
    node[b].connection[i].weight = weight;
    node[b].degree++;
    node[b].strength += weight;
}