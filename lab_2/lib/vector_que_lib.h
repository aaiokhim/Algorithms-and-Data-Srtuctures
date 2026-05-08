#ifndef vector_que_lib_h
#define vector_que_lib_h

#include "passenger_lib.h"

typedef struct Queue {
    int capacity;
    int size;
    int head;
    int tail;
    Passenger **que;
} Queue;

Queue *new_queue(int max_size);
Passenger *top_queue(Queue *que);
int pop_queue(Queue *que, Passenger **pass);
int push_queue(Queue *que, Passenger *pass);
int count_pass(Queue *que);
void output_queue(Queue *que);
void free_queue(Queue *que);

#endif
