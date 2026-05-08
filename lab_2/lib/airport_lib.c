#include "airport_lib.h"


Airport *new_airport(int num_rec, float aver, int max_size) {

    Airport *airport = (Airport*)calloc(1, sizeof(Airport));
    if (airport == NULL) {
        return NULL;
    }

    airport->num_recep = num_rec;

    airport->all_recep = (Reception**) calloc(num_rec, sizeof(Reception*));
    if (airport->all_recep == NULL) {
        free(airport);
        return NULL;
    }

    for (int i = 0; i < num_rec; i++) {
        *(airport->all_recep + i) = new_recep(aver, max_size);
        if (*(airport->all_recep + i) == NULL) {
            free_airport(airport->all_recep, i);
            return NULL;
        }
    }

    return airport;
}

void sort(Airport *airport) {

    qsort(airport->all_recep, airport->num_recep, sizeof(Reception*), &cmp_recep);

}

void output_airport(Airport *airport, int moment) {

    printf("Moment = %d\n", moment);

    for (int i = 0; i < airport->num_recep; i++) {
        printf("№ %d ", i);
        output_recep(*(airport->all_recep + i));
        printf("\n");
    }
}

int check_push(Airport *airport, Passenger **all_pass, int num_pass, int *current_p, int moment, int *change) {

    Passenger *pass = *(all_pass + *current_p);

    int num = 0, tmp = 0;

    sort(airport);

    while (pass->ta <= moment && num < airport->num_recep) {

        tmp = push_recep(*(airport->all_recep + num), pass);

        if (tmp == VECTOR_OVERFLOW) {
            num += 1;
        }

        else if (tmp == ALLOCATION_MEMORY_ERROR) {
            return tmp;
        
        } else {
            *change += 1;

            *current_p += 1;
            if (*current_p < num_pass) {
                pass = *(all_pass + *current_p);
            } else {
                break;
            }
            
            sort(airport);
            num = 0;
        }
    }

    return 0;
}

int check_pop(Airport *airport, int moment, int *change) {

    Passenger *pass = NULL;

    for (int i = 0; i < airport->num_recep; i++) {
        pass = top_recep(*(airport->all_recep + i));
        if (pass == NULL) {
            continue;
        }

        if ((pass->ta + pass->ts) <= moment) {
            pop_recep(*(airport->all_recep + i), &pass);
            *change += 1;
            
            pass = top_recep(*(airport->all_recep + i));
            if (pass != NULL) {
                pass->ta = moment;
            }
        }

    }

    return 0;
}

int check_finish(Airport *airport, int current_p, int num_pass, int *finish) {

    Passenger *pass = NULL;

    if (current_p < num_pass) {
        *finish = 0;
        return 0;
    }

    for (int i = 0; i < airport->num_recep; i++) {
        pass = top_recep(*(airport->all_recep + i));
        if (pass != NULL) {
            *finish = 0;
            return 0;
        }
    }

    *finish = 1;
    return 0;
}

void free_airport(Reception **all_recep, int count) {

    for (int i = 0; i < count; i++) {
        free_recep(*(all_recep + i));
    }
    
    free(all_recep);

}

