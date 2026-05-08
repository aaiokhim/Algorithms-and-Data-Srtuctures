#ifndef list_que_lib_h
#define list_que_lib_h

#include "lib.h"
#include "passenger_lib.h"

typedef struct Node {
    Passenger *data;
    struct Node *next;
} Node;

typedef struct Queue {
    Node *head;
    Node *tail;
} Queue;

Queue *new_queue(int max_size);
Passenger *top_queue(Queue *que);
int pop_queue(Queue *que, Passenger **pass);
int push_queue(Queue *que, Passenger *pass);
int count_pass(Queue *que);
void output_queue(Queue *que);
void free_queue(Queue *que);

#endif


