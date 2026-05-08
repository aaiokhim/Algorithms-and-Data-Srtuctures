#include <stdio.h>
#include <stdlib.h>

#ifndef lib_h
#define lib_h

enum {
    END_OF_FILE,
    ERROR_INIT,
    ERROR_INPUT,
    ALLOCATION_MEMORY_ERROR,
    VECTOR_OVERFLOW,
    VECTOR_UNDERFLOW,
    LIST_UNDERFLOW
};

int get_mod(int *size);
int get_int(int *num);
void error_proc(int tmp);
#endif
