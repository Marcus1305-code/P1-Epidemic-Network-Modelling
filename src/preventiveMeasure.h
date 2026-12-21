#ifndef PREVENTIVE_MEASURE_H
#define PREVENTIVE_MEASURE_H
enum preventive_measure {none, facemasks, social_distancing, both};
void read_if_preventive_measures_are_used(double *facemask, double *distance,
                                          struct node *nodes, int n_node, double *transmission_rate);
#endif