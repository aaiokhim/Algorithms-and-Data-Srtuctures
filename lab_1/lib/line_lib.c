#include <stdio.h>
#include <stdlib.h>
#include "line_lib.h"
#include "lib.h"

int line_init(Line *new_line, int el_num) {

    if (el_num == 0) {
        new_line -> num = 0;
        new_line -> line = NULL;
        return 0;
    }
    
    int *line = (int*)calloc(el_num, sizeof(int));

    if (line == NULL) {
        return 1;
    }

    new_line -> num = el_num;
    new_line -> line = line;

    return 0;
}

int line_input(Line *line) {

    int tmp = 0, el = 0;

    if (line -> num != 0) {
        printf("Enter line elements: ");
    }

    for (int i = 0; i < line -> num; i++) {
        printf("\nline[%d] = ", i);

        tmp = get_int(&el);        
        if (tmp != 0) {
            return -1;
        }

        *(line -> line + i) = el;
    }
    printf("\n");

    return 0;
}

void line_output(const Line *line) {
    for (int i = 0; i < line -> num; i++) {
        printf("%d ", *(line -> line + i)); 
    }

}

void free_line(Line *line) {

    if (line -> num != 0) {
        free(line -> line);
    }    
}


