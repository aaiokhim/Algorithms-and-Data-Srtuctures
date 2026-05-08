#include <stdio.h>
#include "lib/airport_lib.h"

#define AVER 5
#define MAX_SIZE 3

int registration(Airport *airport, Passenger **all_pass, int num_pass);

int main() {

    //обработка входных данных     
    printf("Enter data in the format: <number of check-in desks> id/ta/ts id/ta/ts etc\n");

    int num_rec = 0, num_pass = 0;

    Passenger **all_pass = (Passenger**)calloc(1, sizeof(Passenger*));
    if (all_pass == NULL) {
        return ALLOCATION_MEMORY_ERROR;
    }

    int tmp = data_proc(&all_pass, &num_rec, &num_pass);
    error_proc(tmp);
    if (tmp != 0) {
        free_pass(num_pass, all_pass);
        free(all_pass);
        return tmp;
    }

    //сортировка пассажиров и моментов времени
    qsort(all_pass, (size_t) num_pass, sizeof(Passenger*), &cmp_pass);

    //создание массива очередей и нужного количества очредей

    Airport *airport = new_airport(num_rec, AVER, MAX_SIZE); 

    if (airport == NULL) {
        free_pass(num_pass, all_pass);
        free(all_pass);
        return ALLOCATION_MEMORY_ERROR;
    }

    for (int i = 0; i < num_pass; i++) {

        printf("pass: id %s | ta = %d | ts = %d\n", (*(all_pass + i))->id, (*(all_pass + i))->ta, (*(all_pass + i))->ts);

    }

   //индивидуальное задание 
    tmp = registration(airport, all_pass, num_pass);
    if (tmp != 0) {
        error_proc(tmp);
        free_pass(num_pass, all_pass);
        free(all_pass);
        free_airport(airport->all_recep, airport->num_recep);
        free(airport);

        return tmp;
    }

    free_airport(airport->all_recep, airport->num_recep);
    free_pass(num_pass, all_pass);
    free(all_pass);
    free(airport);

    return 0;

}

int registration(Airport *airport, Passenger **all_pass, int num_pass) {

    int tmp = 0, error = 0, change = 0, current_p = 0, finish = 0, moment = 0;

    //moment = 0

    output_airport(airport, moment); //вывод нулевого состояния
    moment += 1;

    while (finish == 0 && error == 0) {

        tmp = check_pop(airport, moment, &change);

        //push
        if (current_p < num_pass) {
            tmp = check_push(airport, all_pass, num_pass, &current_p, moment, &change);

            if (tmp != 0) {
                error = tmp;
                continue;
            }
        }

        //output
        if (change != 0) {
            output_airport(airport, moment);
        }

        //провекра пусты ли очереди и закончились ли пассажиры
        check_finish(airport, current_p, num_pass, &finish);

        moment += 1;
        change = 0;
    }

    return error;
}


