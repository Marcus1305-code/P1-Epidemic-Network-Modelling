#include <stdio.h>
#include "procesData.h"
void read_if_preventive_measures_are_used(int facemasks, int social_distancing) {
    printf("is facemasks used?\n");
    scanf("%d", &facemasks);
    printf("is social distancing used?\n");
    scanf("%d", &social_distancing);
}
void calc_transmission_with_facemasks(int facemasks, int transmission_rate) {
    //her skal der bare vides hvordan vi indlæser facemasks
    transmission_rate /= facemasks;
}
void calc_weight_with_social_distancing(struct node *node, int n_node, int social_distancing) {
    //igen her skal der vides hvordan der skal indlæses soical distanceing om hvilken værdi som det indlæses
    for (int i = 0; i < n_node; i++) {
        for (int j = 0; j < node[i].degree; j++) {
            node[i].connection[j].weight /= social_distancing;
        }
    }
}
void combined_effect() {
    

}