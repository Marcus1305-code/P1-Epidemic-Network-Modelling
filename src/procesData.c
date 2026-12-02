#include <stdio.h>
#include <stdlib.h>

#include "personsArray.h"
#include "inputParameter.h"

double calc_of_probability_of_getting_infectious(struct person *persons, int number_of_people,
                                                 double transmission);
double calc_of_prediction(int susceptible_count, int exposed_count, int infection_count, int recovered_count,
                          int time, double lambda, struct person *persons) {

// skal ha loop hvor der kan ændres i struction kommer nok til at være en hjælpe function
    srand((unsigned int)time(NULL));
    double p = 0;
    int chance = (int)(lambda * 100);
    int transmission_prob;
    for (int i = 0; i < time; i++) {
        transmission_prob = rand() % chance + 1;

        if (persons[i].state == 0 && persons[i].state2 == 2) {
            if (transmission_prob <= chance) {
                persons[i].state = 1;
                susceptible_count--;
                //skal måske slette persons[i].exposed_day
                persons[i].exposed_day = 5;
            }
        }
        //skal tælle ned hver gang der er en iteration af i
        for (int j = 5; j > 0; j--) {
            //skal frigive vores exposed state og gøre ham til infected
            if (j == 0) {
                persons[j].state = 2;
            }
        }
        // skal måske laves til en else if
        if (persons[i].state == 2 && persons[i].state2 == 0) {
            if (transmission_prob <= chance) {
                persons[i].state2 = 1;
                susceptible_count--;
            }
        }

        //vi skal lave et loop som en duration for de forskellige det gøres ved et loop her i
        //skal bruge calc_of_probability_of_getting_infectious flere gange-
        //til at udregne chance for at bruge syg i en bestemt tid
    }
    return 0;
}
//skal ha en tidsstyring af revocerd og infectioned og exposed altså hvor lægde de er i forskellige steder


//overvej og brug size istead for antal af personer da den indholder alle conections
//lige nu udregner den chance for at blive syg og små bare bruge degree hvis jeg forstår det rigtigt
double calc_of_probability_of_getting_infectious(struct person *persons, int number_of_people,
                                                 double transmission) {
    double lambda;
    for (int i = 0; i < number_of_people; i++) {
        if ((persons[i].state == 0 && persons[i].state2 == 2) ||
            (persons[i].state == 2 && persons[i].state2 == 0)) {
            persons[i].hazard += 1;
            lambda = persons[i].hazard * transmission;
            } else {
                persons[i].hazard = 0;
            }
    }
    return lambda;
}

double avg_calc_of_degree(struct person *persons, int size) {
    double avg = 0;
    int count = 0;
    for (int i = 0; i < size; i++) {
        avg = persons[i].degree;
        count++;
    }
    // c værdi
    return avg / count;
}
//ved ikke om er relevant
double calc_of_beta(struct person *persons, int size, double probability_of_infection) {
    double beta = 0;
    double c = 0;
    c = avg_calc_of_degree(persons, size);
    beta = c * probability_of_infection;
    return beta;
}

int maxima_of_infected_individuals(struct person *persons, int time) {
    int maxima = 0;
    for (int i = 0; i < time; i++) {

    }
    return maxima;
}