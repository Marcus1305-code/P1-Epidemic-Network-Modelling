#include <stdio.h>
#include <stdlib.h>

#include "procesData.h"

enum preventive_measure {none, facemasks, social_distancing, both};
void calc_transmission_with_facemasks(double *facemask, double *transmission_rate);
void calc_weight_with_social_distancing(struct node *nodes, int n_node, double *distance);
void combined_effect(struct node *nodes, int n_node, double *transmission_rate, double *facemask, double *distance);

void read_if_preventive_measures_are_used(double *facemask, double *distance,
                                          struct node *nodes, int n_node, double *transmission_rate) {
    printf("want preventive measure?\n");
    printf("0 for none\n");
    printf("1 for facemask\n");
    printf("2 for social distancing\n");
    printf("3 for both facemask and social distancing\n");
    enum preventive_measure preventive_measure;
    scanf(" %d", &preventive_measure);
    switch (preventive_measure) {
        case 0:

            break;
        case 1:
            printf("The effect of the mask can be round 50%% to 98%%\n");
            scanf(" %lf", facemask);
            calc_transmission_with_facemasks(facemask, transmission_rate);
            break;
        case 2:
            printf("distance can be 1m, 1.5m or 2m where the result is reducered by 1/3\n");
            scanf(" %lf", distance);
            if (*distance == 1) {
                *distance = 1;
            } else if (*distance == 1.5) {
                *distance = 2;
            } else if (*distance == 2) {
                *distance = 3;
            } else {
                printf("value is not defined for this program\n");
                exit(1);
            }
            calc_weight_with_social_distancing(nodes, n_node, distance);
            break;
        case 3:
            printf("The effect of the mask can be round 50%% to 98%%\n");
            scanf(" %lf", facemask);
            printf("distance can be 1m, 1.5m or 2m where the result is reducered by 1/3\n");
            scanf(" %lf", distance);
            if (*distance == 1) {
                *distance = 1;
            } else if (*distance == 1.5) {
                *distance = 2;
            } else if (*distance == 2) {
                *distance = 3;
            } else {
                printf("value is not defined for this program\n");
                exit(1);
            }
            combined_effect(nodes, n_node, transmission_rate, facemask, distance);
            break;
        default:
            break;
    }
}
void calc_transmission_with_facemasks(double *facemask, double *transmission_rate) {
    //her skal der bare vides hvordan vi indlæser facemasks
    *facemask = 1 - *facemask;
    *transmission_rate *= *facemask;
}
void calc_weight_with_social_distancing(struct node *nodes, int n_node, double *distance) {
    //skal lige kigges på igen
    for (int i = 0; i < n_node; i++) {
        for (int j = 0; j < nodes[i].degree; j++) {
            nodes[i].connection[j].weight /= *distance;
        }
    }
}
void combined_effect(struct node *nodes, int n_node, double *transmission_rate, double *facemask, double *distance) {
    calc_transmission_with_facemasks(facemask, transmission_rate);
    calc_weight_with_social_distancing(nodes, n_node, distance);
}