#include "vector_que_lib.h"

Queue *new_queue(int max_size) {

    Queue *que = (Queue*) calloc(1, sizeof(Queue));
    if (que == NULL) {
        return NULL;
    }

    que->que = (Passenger**) calloc(max_size, sizeof(Passenger*));
    if (que->que == NULL) {
        free(que);
        return NULL;
    }

    que->capacity = max_size;
    que->tail = 0;
    que->head = 0;
    que->size = 0;

    return que;

}

Passenger *top_queue(Queue *que) {

    if (que->size == 0) {
        return NULL;
    }

    Passenger *pass = *(que->que + que->head);

    return pass;

}

int pop_queue(Queue *que, Passenger **pass) {

    if (que->size == 0) {
        return VECTOR_UNDERFLOW;
    }

    if (pass != NULL) {
        *pass = *(que->que + que->head);
    }

    que->head = (que->head + 1) % que->capacity;
    que->size -= 1;

    return 0;

}

int push_queue(Queue *que, Passenger *pass) {


    if (que->size != 0 && que->head == que->tail) {
        return VECTOR_OVERFLOW;
    }

    *(que->que + que->tail) = pass;
    
    que->tail = (que->tail + 1) % que->capacity;
    que->size += 1;

    return 0;

}

int count_pass(Queue *que) {

    return que->size;

}

void output_queue(Queue *que) {

    int head = que->head;

    printf("|| ");

    for (int i = 0; i < que->size; i++) {
        output_id(*(que->que + head));
        head = (head + 1) % que->capacity;
        if (i + 1 != que->size) {
            printf(" | ");
        }
    }
}

void free_queue(Queue *que) { //для экстренного освобождения в случае ошибки
    free(que->que);
    free(que);
}

