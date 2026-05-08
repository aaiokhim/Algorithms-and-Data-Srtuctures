#include "passenger.h"

#define SPACES " \t\n"
#define SLASH "/"
#define CAP  5

int data_proc(Passenger ***all_pass, int *num_que, int *num_pass) {

    char *data = NULL;
    size_t len = 0; 
    int nread = 0;
    int ta = 0, ts = 0, capacity = 1;
    char *id = NULL;
    char *point = NULL;
    Passenger *new;

    nread = getline(&data, &len, stdin);
    if (nread == -1) {
        return END_OF_FILE;
    }

    point = strtok(data, SPACES);
    if (point == NULL) {
        free(data);
        return ERROR_INPUT;
    }

    *num_que = atoi(point);
    if (*num_que <= 0) {
        free(data);
        return ERROR_INPUT;
    }

    point = strtok(NULL, SLASH);

    while (point != NULL) {

        id = strdup(point);
        if (id == NULL) {
            free(data);
            free_pass(*num_pass, *all_pass);
            return ALLOCATION_MEMORY_ERROR;
        }

        point = strtok(NULL, SLASH);
        if (point == NULL) {
            free(id);
            free(data);
            free_pass(*num_pass, *all_pass);
            return ALLOCATION_MEMORY_ERROR;
        }

        ta = atoi(point);
        if (ta <= 0) {
            free(id);
            point = strtok(NULL, SPACES);
            free(data);
            free_pass(*num_pass, *all_pass);
            return ERROR_INPUT;            
            //continue;
        }

        point = strtok(NULL, SPACES);
        if (point == NULL) {
            free(id);
            free(data);
            free_pass(*num_pass, *all_pass);
            return ALLOCATION_MEMORY_ERROR;
        }

        ts = atoi(point);
        if (ta <= 0) {
            free(id);
            point = strtok(NULL, SLASH);
            free(data);
            free_pass(*num_pass, *all_pass);
            return ERROR_INPUT;            
            //continue;
        }

        *num_pass += 1;

        if (*num_pass >= capacity) {
            capacity *= 2;

            Passenger **stt = (Passenger**)realloc(*all_pass, capacity * sizeof(Passenger*));
            if (stt == NULL) {
                free_pass(*num_pass, *all_pass);
                free(id);
                free(data);
                return ALLOCATION_MEMORY_ERROR;
            }

            *all_pass = stt;

        }

        new = new_pass(&id, ta, ts);
        if (new == NULL) {
            free(id);
            free(data);
            free_pass(*num_pass, *all_pass);
            return ALLOCATION_MEMORY_ERROR;
        }

        *(*all_pass + *num_pass - 1) = new;

        //*num_pass += 1;

        point = strtok(NULL, SLASH);

    }

    if (*num_pass == 0) {
        free(*all_pass);
        free(data);
        return 0;
    }

    Passenger **stt = (Passenger**) realloc(*all_pass, *num_pass * sizeof(Passenger*));
    if (stt == NULL) {
        free_pass(*num_pass, *all_pass);
        free(data);
        return ALLOCATION_MEMORY_ERROR;
    }

    *all_pass = stt;

    free(data);

    return 0;

}


Passenger *new_pass(char **id, int ta, int ts) {

    Passenger *pass = (Passenger*) calloc(1, sizeof(Passenger));
    if (pass == NULL) {
        return NULL;
    }

    pass->id = *id;
    pass->ta = ta;
    pass->ts = ts;

    return pass;
}

int cmp_pass(const void *data1, const void *data2) {

    Passenger **pass1 = (Passenger**) data1;
    Passenger **pass2 = (Passenger**) data2;

    //printf("\n here\n");

    //printf("pass1 | id %s | ta %d | ts %d \n", (*pass1)->id, (*pass1)->ta, (*pass1)->ts);

    //printf("pass2 | id %s | ta %d | ts %d \n", (*pass2)->id, (*pass2)->ta, (*pass2)->ts);

    return (*pass1)->ta - (*pass2)->ta;
}

void output_id(const Passenger *pass) {
    printf("%s", pass->id);
}

void free_pass(int count, Passenger **all_pass) {

    for (int i = 0; i < count; i++) {
        free((*(all_pass + i))->id);
        free(*(all_pass + i));
    }
}


