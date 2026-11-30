#include <stdio.h>
#include <stdlib.h>
#define max_length  100;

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

int scan_file(FILE *f, int *number_of_people, int *number_of_edges, struct person *persons) {

    int index = 0;
    int count = 0;
    int ch;
    int last_char = '\n';

    while ((ch = fgetc(f)) != EOF) {
        if (ch == '\n') {
            count++;
        }
        last_char = ch;
    }
    if (last_char != '\n') {
        count++;
    }
    rewind(f);


    return count;
}
struct person *file_info(FILE *f, int count, int *number_of_people, int *number_of_edges) {
    int index = 0;
    struct person *persons;
    persons = malloc(sizeof(*persons) * count);

    fscanf(f, "%d, %d", number_of_people, number_of_edges);
    while (fscanf(f, "%s, %d, %s, %d, %d", persons[index].name, &persons[index].state,
        persons[index].name2, &persons[index].state2, &persons[index].degree) == 5) {
        index++;
    }
    return persons;
}