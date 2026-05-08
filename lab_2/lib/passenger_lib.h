#ifndef passenger_h
#define passenger_h

#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include "my_lib.h"

typedef struct Passenger {
    char *id;
    int ta; 
    int ts;
} Passenger;

int data_proc(Passenger ***all_pass, int *num_que, int *num_pass);
int cmp_pass(const void *data1, const void *data2);
void output_id(const Passenger *pass);
Passenger *new_pass(char **id, int ta, int ts);
void free_pass(int count, Passenger **all_pass);

#endif

