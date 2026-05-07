#include <stdio.h>
#include <stdlib.h>
#include "lib/matrix_lib.h"
#include "lib/line_lib.h"
#include "lib/lib.h"

int aver_len(const Line *line);
int len_int(int num);
int fill_new_matr(const Matrix *matr, Matrix *new_matr);
int fill_line(const Line *line, Line *new_line, int aver);

int main() {

    int num_lines = 0, tmp = 0;

    Matrix *matr = NULL;
    Matrix *new_matr = NULL;

    printf("Enter number of lines --> ");
    tmp = get_mod(&num_lines);
    if (tmp != 0) {
        printf("End of program\n");
        return 0;
    }

    matr = matrix_new(num_lines);
    if (matr == NULL) {
        printf("Memory allocation error\n");
        return 1;
    }

    new_matr = matrix_new(num_lines);
    if (new_matr == NULL) {
        free_matrix(matr);
        printf("Memory allocation error\n");
        return 1;
    }

    tmp = matrix_input(matr);

    if (tmp == EOF) {
        free_matrix(new_matr);
        printf("End of program\n");
        return 0;
    } 
    if (tmp != 0) {
        free_matrix(new_matr);
        printf("Memory allocation error\n");
        return 1;
    }

    tmp = fill_new_matr(matr, new_matr);
    if (tmp != 0) {
        printf("Memory allocation error\n");
        free_matrix(matr);
        
        return 1;
    }

    printf("Original marix:\n");
    matrix_output(matr);

    printf("New matrix:\n");
    matrix_output(new_matr);

    free_matrix(matr);
    free_matrix(new_matr);

    return 0;
}

int fill_new_matr(const Matrix *matr, Matrix *new_matr) {

    int aver = 0, tmp = 0;

    for (int i = 0; i < matr -> num; i++) {
        aver = aver_len(matr -> matr + i);

        tmp = fill_line(matr -> matr + i, new_matr -> matr + i, aver);
        if (tmp != 0) {
            free_matrix(new_matr);
            return 1;
        }
    } 

    return 0;
}

int fill_line(const Line *line, Line *new_line, int aver) {

    int tmp = 0, len = 0;

    tmp = line_init(new_line, line->num);
    if (tmp != 0) {
        return 1;
    }
   
    int ind = 0;

    for (int i = 0; i < line->num; i++) {
        len = len_int(*(line->line + i));
        if (len > aver) {
            *(new_line->line + ind) = *(line->line + i);
            ind += 1;
        }
    }

    if (ind == 0) {
        new_line->num = 0;
        free(new_line->line);
        new_line->line = NULL;
        return 0;
    }

    int *state = (int*) realloc(new_line -> line, ind * sizeof(int));
    if (state == NULL) {
        return 2;
    }
    new_line -> line = state;
    new_line -> num = ind;

    return 0;
}

int aver_len(const Line *line) {
    int all_sum = 0, aver = 0;

    if (line -> num == 0) {
        return 0;
    }

    for (int i = 0; i < line -> num; i++) {
        all_sum += len_int(*(line -> line + i));
    }

    aver = all_sum / (line -> num);

    return aver;
}

int len_int(int num) {
    int len = 0;

    if (num < 0) {
        num *= -1;
    }

    if (num == 0) {
        return 1;
    }

    while (num > 0) {
        len += 1;
        num /= 10;
    }
    
    return len;
}


