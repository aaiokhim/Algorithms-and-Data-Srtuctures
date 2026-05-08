#include "lib.h"

int get_mod(int *size) {
    int tmp = 0;
    char *state = "";    

    while (tmp == 0 || *size < 0) {
        printf("%s", state);
        tmp = scanf("%d", size);
        if (tmp == EOF) {
            return EOF;
        }
        state = "\nInput error, please try again --> ";
        scanf("%*[^\n]");
        scanf("%*c");
    }
    
    return 0;
}

int get_int(int *num) {
    int tmp = 0;
    char *state = "";    

    while (tmp == 0) {
        printf("%s", state);
        tmp = scanf("%d", num);
        if (tmp == EOF) {
            return EOF;
        }
        state = "\nInput error, please try again --> ";
        scanf("%*[^\n]");
        scanf("%*c");
    }
    
    return 0;
}

void error_proc(int tmp) {

    switch (tmp) {
        case ERROR_INIT:
            printf("ERROR_INIT\n");
            break;

        case ERROR_INPUT:
            printf("ERROR_INPUT\n");
            break;

        case ALLOCATION_MEMORY_ERROR:
            printf("ALLOCATION_MEMORY_ERROR\n");
            break;

        case VECTOR_OVERFLOW:
            printf("VECTOR_OVERFLOW\n");
            break;

        case VECTOR_UNDERFLOW:
            printf("VECTOR_UNDERFLOW\n");
            break;

        case LIST_UNDERFLOW:
            printf("LIST_UNDERFLOW\n");
            break;

    }
}

