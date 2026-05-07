#include <stdio.h>
#include <stdlib.h>
#include "matrix_lib.h"
#include "lib.h"

Matrix *matrix_new(int line_num) {

    Matrix *matr = (Matrix*) calloc(1, sizeof(Matrix));

    if (matr == NULL) {
        return NULL;
    }

    if (line_num == 0) {
        matr -> num = 0;
        matr -> matr = NULL;
        return matr;
    }

    Line *lines = (Line*) calloc(line_num, sizeof(Line));

    if (lines == NULL) {
        return NULL;
    }

    matr -> num = line_num;
    matr -> matr = lines;

    return matr;
}

int matrix_input(Matrix *matr) {
    int tmp = 0, num_el = 0;

    for (int i = 0; i < matr -> num; i++) {
        printf("Enter number of elements --> ");
        tmp = get_mod(&num_el);
        if (tmp != 0) {
            matr -> num = i;
            free_matrix(matr);
            return EOF;
        }

        tmp = line_init(matr -> matr + i, num_el);
        if (tmp != 0) {
            matr -> num = i; 
            free_matrix(matr);
            return 1;
        }

        tmp = line_input(matr -> matr + i);
        if (tmp != 0) {
            matr -> num = i + 1;
            free_matrix(matr);
            return EOF;
        }
    }

    return 0;
}

void matrix_output(const Matrix *matr) {

    for (int i = 0; i < matr -> num; i++) {
        line_output(matr -> matr + i);
        printf("\n");
    }

}

void free_matrix(Matrix *matr) {

    for (int i = 0; i < matr -> num; i++) {
        free_line(matr -> matr + i);
    }

    free(matr -> matr);
    free(matr);
}



