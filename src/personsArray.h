#ifndef PERSONS_ARRAY_H
#define PERSONS_ARRAY_H

#define max_length 30

enum seir {
    susceptible,
    exposed,
    infected,
    recovered
};

struct person {
    char name[max_length];
    enum seir state;
    char name2[max_length];
    enum seir state2;
    int degree;
    int hazard;
    int exposed_day;
};

struct person *scan_file(FILE *f);

#endif