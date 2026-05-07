#include <stdio.h>
#include <stdlib.h>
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


