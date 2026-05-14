#include "lib.h"

int get_mod(int *size) {
    int tmp = 0;
    char *state = "";    

    while (tmp == 0 && *size < 0) {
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

int get_unsigned(unsigned int *size) {
    int tmp = 0;
    char *state = "";    

    int mod = -1;

    while (tmp == 0 && mod < 0) {
        printf("%s", state);
        tmp = scanf("%d", &mod);
        if (tmp == EOF) {
            return EOF;
        }
        state = "\nInput error, please try again --> ";
        scanf("%*[^\n]");
        scanf("%*c");
    }
    
    *size = (unsigned int) mod;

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

