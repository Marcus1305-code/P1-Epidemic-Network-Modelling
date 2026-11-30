#include <stdio.h>
#include <stdlib.h>

#include "fileReader.h"
#include "graphvizOutputFile.h"
#include "inputParameter.h"
#include "personsArray.h"
#include "preventiveMeasure.h"
#include "procesData.h"

int main() {
    int transmission, recovery, incubation;
    read_file(&transmission, &recovery, &incubation);
    FILE *f = fopen("chatgpt_data.txt", "r");
    if (f == NULL) {
        printf("tom");
        exit(1);
    }


    struct person *persons = scan_file(f);

    printf("transmission");
    

}