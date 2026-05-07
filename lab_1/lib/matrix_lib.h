#include "line_lib.h"
#ifndef matrix_lib_h
#define matrix_lib_h

typedef struct Matrix {
    int num;
    Line *matr;
} Matrix;

Matrix *matrix_new(int line_num);
int matrix_input(Matrix *matr);
void matrix_output(const Matrix *matr);
void free_matrix(Matrix *matr);

#endif
