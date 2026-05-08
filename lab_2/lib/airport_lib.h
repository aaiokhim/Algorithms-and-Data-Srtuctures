#ifndef airport_lib_h
#define airport_lib_h

#include <stdio.h>
#include "reception_lib.h"

typedef struct Airport {
    Reception **all_recep;
    int num_recep;
} Airport;

int check_push(Airport *airport, Passenger **all_pass, int num_pass, int *current_p, int moment, int *change);
int check_pop(Airport *airport, int moment, int *change);
int check_finish(Airport *airport, int current_p, int num_pass, int *finish);
Airport *new_airport(int num_rec, float aver, int max_size);
void sort(Airport *airport);
void output_airport(Airport *airport, int moment);
void free_airport(Reception **all_recep, int count);

#endif


