#include <stdio.h>
#include <stdlib.h>

#include "fileReader.h"
#include "graphvizOutputFile.h"
#include "inputParameter.h"
#include "personsArray.h"
#include "preventiveMeasure.h"
#include "procesData.h"

int main() {
    int transmission, recovery, incubation, number_of_people, number_of_edges;
    //måske emum med preventive measure for de 2 forskellige
    read_file(&transmission, &recovery, &incubation);
    printf("%d, %d, %d", transmission, recovery, incubation);
    FILE *f = fopen("chatgpt_data.txt", "r");
    if (f == NULL) {
        printf("tom");
        exit(1);
    }
    scan_file(f);

    struct person *persons = scan_file(f);



    free(persons);
}