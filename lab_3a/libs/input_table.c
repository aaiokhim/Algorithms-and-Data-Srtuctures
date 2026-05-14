#include "input_table.h"

int get_key(unsigned int *key) {

    *key = 0;
    int tmp = 0;
    char *state = "";

    printf("Input the element key, it can not be null\n-->  ");

    while (*key <= 0 && tmp != EOF) {
        printf("%s", state);
        tmp = get_unsigned(key);
        state = "\nInput error: key can not be null, please try again --> ";
    }

    return tmp;
}

int get_par(unsigned int *par) {

    *par = 0;
    int tmp = 0;

    printf("Input the par element key, it can be null\n-->  ");

    tmp = get_unsigned(par);

    return tmp;

}

char *my_readline(const char *prompt) {

    char *buf = (char*)calloc(101, sizeof(char));
    if (buf == NULL) {
        return NULL;
    }

    char *str = (char*)calloc(100, sizeof(char));
    if (str == NULL) {
        free(buf);
        return NULL;
    }

    int n;
    unsigned int len = 0, volume = 100, read = 0;

    printf("%s", prompt);
    while ((n = scanf("%100[^\n]", buf)) != 0) { 
        read = strlen(buf);
        if (n == EOF) {
            free(buf);
            free(str);
            return NULL;
        } 

        if (len + 1 > volume) {
            volume *= 2;
            char *tmp = (char*)realloc(str, volume);
            if (tmp == NULL) {
                free(buf);
                free(str);
                return NULL;
            } else {
                str = tmp;
            } 
        }

        memcpy(str + len, buf, read);
        len += read;
    }

    scanf("%*c");

    char *tmp = (char*)realloc(str, len + 1);
    if (tmp == NULL) {
        free(buf);
        free(str);
        return NULL;
    } else {
        str = tmp;
    }
    *(str + len) = '\0';
    free(buf);

    return str;
}

char *file_readline(FILE *file) {

    char *buf = (char*)calloc(101, sizeof(char));
    if (buf == NULL) {
        return NULL;
    }

    char *str = (char*)calloc(100, sizeof(char));
    if (str == NULL) {
        free(buf);
        return NULL;
    }

    int n;
    unsigned int len = 0, volume = 100, read = 0;

    while ((n = fscanf(file, "%100[^\n]", buf)) != 0) { 
        read = strlen(buf);
        if (n == EOF) {
            free(buf);
            free(str);
            return NULL;
        } 

        if (len + 1 > volume) {
            volume *= 2;
            char *tmp = (char*)realloc(str, volume);
            if (tmp == NULL) {
                free(buf);
                free(str);
                return NULL;
            } else {
                str = tmp;
            } 
        }

        memcpy(str + len, buf, read);
        len += read;
    }

    fscanf(file, "%*c");

    char *tmp = (char*)realloc(str, len + 1);
    if (tmp == NULL) {
        free(buf);
        free(str);
        return NULL;
    } else {
        str = tmp;
    }
    *(str + len) = '\0';
    free(buf);

    return str;
}

