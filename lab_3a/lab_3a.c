#include <stdio.h>
#include <stdlib.h>
#include "libs/table.h"
#include "libs/lib.h"
#include "libs/input_table.h"
#include <string.h>

void help_menu();
int proc(int state, Table *table);
int add(Table *table);
int remove_el(Table *table, int state);
int find(Table *table, Table *copy, int stt);
int read_file(Table *table);

int main() {

    int tmp = 0, state = 0, error = 0;

    Table *table = new_table();
    if (table == NULL) {
        tmp = ALLOCATION_MEMORY_ER;
        error_proc(&tmp);
        return tmp;
    }

    while (error == 0) {
        help_menu();
        if ((error = scanf("%d", &state)) == EOF) {
            continue;
        }

        printf("\n");

        error = proc(state, table);
        error_proc(&error);
        //printf("error = %d\n", error);
    }

    free_table(table);

    error_proc(&error);
    return error;
}


int proc(int state, Table *table) {

    int tmp = 0, stt = 0;
    Table *copy = NULL;

    switch (state) {

        case 0: //add_node

            tmp = add(table);

            break;

        case 1: //remove_node

            stt = 0;
            tmp = remove_el(table, stt);

            break;

        case 2: //remove_own

            stt = 1;
            tmp = remove_el(table, stt);

            break;

        case 3: //find_node
            stt = 0;

            copy = new_table();
            if (copy == NULL) {
                tmp = ALLOCATION_MEMORY_ER;
            }

            tmp = find(table, copy, stt);
            if (tmp != 0) {
                free_table(copy);
                break;
            }

            printf("New table --> \n");
            output_table(copy);
            free_table(copy);

            break;

        case 4: //find to par
            stt = 1;

            copy = new_table();
            if (copy == NULL) {
                tmp = ALLOCATION_MEMORY_ER;
            }

            tmp = find(table, copy, stt);
            if (tmp != 0) {
                free_table(copy);
                break;
            }

            printf("New table --> \n");
            output_table(copy);
            free_table(copy);

            break;

        case 5: //output

            output_table(table);
            break;

        case 6: //read_of_file

            tmp = read_file(table);
            break;

        case 7: //end of program

            tmp = EOF;
            break;
    }

    return tmp;
}

int add(Table *table) {

    unsigned int key = 0, par = 0;
    int tmp = 0;

    tmp = get_key(&key);
    if (tmp != 0) {
        return EOF;
    }

    tmp = get_par(&par);
    if (tmp != 0) {
        return EOF;
    }

    char *info = my_readline("Input information --> ");
    if (info == NULL) {
        return EOF;
    }

    tmp = add_element(table, key, par, info);

    free(info);

    return tmp;

}

int remove_el(Table *table, int state) {

    unsigned int key = 0;
    int tmp = 0;

    tmp = get_key(&key);
    if (tmp != 0) {
        return EOF;
    }

    if (state == 0) {
        tmp = remove_kids(table, key);
    } else {
        tmp = remove_element(table, key);
    }

    return tmp;

}

int find(Table *table, Table *copy, int stt) {

    unsigned int key = 0;
    int tmp = 0;

    tmp = get_key(&key);
    if (tmp != 0) {
        return EOF;
    }

    if (stt == 0) {
        tmp = find_element(table, copy, key);
    } else {
        tmp = find_kids(table, copy, key);
    }

    return tmp;

}

int read_file(Table *table) {

    char *file_name = NULL;
    int tmp = 0;

    printf("Input file name:\n");

    scanf("%*c");

    file_name = my_readline("--> ");
    if (file_name == NULL) {
        return EOF;
    }

    tmp = read_txt(table, file_name);

    free(file_name);
    return tmp;

}

void help_menu() {

    printf("Select table action: \n");
    printf("0 | Add element to table; \n1 | Remove recursion element; \n2 | Remove by own key; \n3 | Find an element in the table using its own key; \n4 | Find elements in the table using their par key; \n5 | Output table; \n6 | Read file txt; \n7 | End of program. \n--> ");

}


