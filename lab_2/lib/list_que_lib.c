#include "list_que_lib.h"

Queue *new_queue(int max_size) {

    Queue *que = (Queue*) calloc(1, sizeof(Queue));
    if (que == NULL) {
        return NULL;
    }

    que->head = NULL;
    que->tail = NULL;

    int i = 4 + max_size;
    max_size = i + 1;

    return que;
}

Passenger *top_queue(Queue *que) {

    if (que->head == NULL) {
        return NULL;
    }

    Passenger *pass = que->head->data;

    return pass;
}

int pop_queue(Queue *que, Passenger **pass) {

    if (que->head == NULL) {
        return LIST_UNDERFLOW;
    }

    if (pass != NULL) {
        *pass = que->head->data;
    }

    que->head->data = NULL;

    Node *node = que->head->next;
    free(que->head);

    que->head = node;

    return 0;
}

int push_queue(Queue *que, Passenger *pass) {

    Node *node = (Node*) calloc(1, sizeof(Node));
    if (node == NULL) {
        return ALLOCATION_MEMORY_ERROR;
    }

    node->next = NULL;
    node->data = pass;

    if (que->head == NULL) {
        que->head = node;
        que->tail = node;
        return 0;
    }

    que->tail->next = node;
    que->tail = node;

    return 0;
}

int count_pass(Queue *que) {

    int count = 0;
    Node *node = que->head;

    while (node != NULL) {
        node = node->next;
        count += 1;
    }

    return count;

}

void output_queue(Queue *que) {

    Node *node = que->head;

    printf("|| ");

    while (node != NULL) {
        output_id(node->data);
        node = node->next;
        if (node != NULL) {
            printf(" | ");
        }
    }

}

void free_queue(Queue *que) { //для экстренного освобождения в случае ошибки

    Node * node = que->head;
    while (que->head != NULL) {

        node = que->head->next;
        free(que->head);
        que->head = node;
    }    

    free(que);

}

