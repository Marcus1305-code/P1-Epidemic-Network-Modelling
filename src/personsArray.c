#include <stdio.h>
#include <stdlib.h>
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
};

struct person* scan_file(FILE *f, int *number_of_people, int *number_of_edges) {

    int index = 0;
    fscanf(f, "%d, %d", number_of_people, number_of_edges);
    struct person *persons = malloc(sizeof(struct person) * *number_of_edges);
    if (persons == NULL) {
        printf("can't allocate memory");
        exit(1);
    }

    while (fscanf(f, "%s, %d, %s, %d, %d", persons[index].name, &persons[index].state,
        persons[index].name2, &persons[index].state2, &persons[index].degree) == 5) {
        index++;
    }
    return persons;
}
//indlæsning af tal og gemme dem i variabler
int calc_for_states(int size, struct person *persons, int *susceptible_count, int *exposed_count,
                    int *infection_count, int *recovered_count) {
    int maxima = 0;
    for (int i = 0; i < size; i++) {
        switch (persons[i].state) {
            case susceptible:
                susceptible_count++;
                break;
            case exposed:
                exposed_count++;
                break;
            case infected:
                infection_count++;
                break;
            case recovered:
                recovered_count++;
                break;
        }
    }
    return maxima;
}