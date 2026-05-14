#include <string.h>
#include "table.h"
#include "table_lib.h"
#include "lib.h"
#include "input_table.h"

#define SPACES " \t"

Table *new_table() {

    Table *table = (Table*)calloc(1, sizeof(Table));

    return table;

}

Errors add_element(Table *table, unsigned int key, unsigned int par, const char *info) {

    int tmp = 0;
    Key_Space *ptr = NULL;

    ptr = find_node_key(table->ks, key);
    if (ptr != NULL) {
        return DOUBLE_KEY_ER;
    }

    ptr = find_node_key(table->ks, par);
    if (ptr == NULL && par != 0) {
        return PAR_ER;
    }

    Key_Space *node = new_node();
    if (node == NULL) {
        return ALLOCATION_MEMORY_ER;
    }

    tmp = fill_node(key, par, info, node);
    if (tmp != 0) {
        return tmp;
    }

    add_node(table, node);

    return OK_ER;

}

void add_node(Table *table, Key_Space *node) {

    node->next = table->ks;

    table->ks = node;

}

Errors find_element(const Table *table, Table *copy, unsigned int key) {

    Key_Space *node = find_node_key(table->ks, key);
    if (node == NULL) {
        return KEY_NOT_FINDED_ER;
    }

    Key_Space *new = new_node();
    if (new == NULL) {
        return ALLOCATION_MEMORY_ER;
    }

    int tmp = fill_node(node->key, node->par, node->info, new);
    if (tmp != 0) {
        free(new);
        return tmp;
    }

    add_node(copy, new);

    return OK_ER;

}

Errors find_kids(const Table *table, Table *copy, unsigned int par) {

    Key_Space *ptr = NULL;
    Key_Space *new = NULL;
    int tmp = 0;

    ptr = find_node_par(table->ks, par);

    while (ptr != NULL) {

        new = new_node();
        if (new == NULL) {
            return ALLOCATION_MEMORY_ER;
        }

        tmp = fill_node(ptr->key, ptr->par, ptr->info, new);
        if (tmp != 0) {
            free(new);
            return tmp;
        }

        add_node(copy, new);

        ptr = find_node_par(ptr->next, par);

    }

    return OK_ER;

}

Key_Space *find_node_par(Key_Space *head, unsigned int par) {

    Key_Space *ptr = head;

    while (ptr != NULL && ptr->par != par) {
        ptr = ptr->next;
    }

    return ptr;

}

Key_Space *find_node_key(Key_Space *head, unsigned int key) {

    Key_Space *ptr = head;

    while (ptr != NULL && ptr->key != key) {
        ptr = ptr->next;
    }

    return ptr;
}


Errors remove_kids(Table *table, unsigned int key) {

    Key_Space *ptr = find_node_key(table->ks, key);

    if (ptr == NULL) {
        return OK_ER;
    }

    remove_node(table, key); //remove_own

    unsigned int new_key = 0;

    free_node(ptr);
//нужно ли вызывать поиск от начала таблицы или можно передать другой параметр?
    while ((ptr = find_node_par(table->ks, key)) != NULL) {

        new_key = ptr->key;
        remove_kids(table, new_key);

    }

    return OK_ER;

}

Errors remove_element(Table *table, unsigned int key) {

    Key_Space *ptr = find_node_par(table->ks, key);
    if (ptr != NULL) {
        return IS_PAR_ER;
    }

    ptr = find_node_key(table->ks, key);

    if (ptr != NULL) {
        remove_node(table, key);

        free_node(ptr);

        return OK_ER;
    }

    return KEY_NOT_FINDED_ER;

}

Key_Space *new_node() {

    Key_Space *node = (Key_Space*) calloc(1, sizeof(Key_Space));
    return node;

}

Errors fill_node(unsigned int key, unsigned int par, const char *info, Key_Space *node) {

    node->key = key;
    node->par = par;
    node->info = strdup(info);
    if (node->info == NULL) {
        return ALLOCATION_MEMORY_ER;
    }

    node->next = NULL;

    return OK_ER;
}

Errors remove_node(Table *table, unsigned int key) {

    Key_Space *ptr = table->ks;
    Key_Space *prev = table->ks;

    while (ptr != NULL && ptr->key != key) {

        if (prev != ptr) {
            prev = prev->next;
        }

        ptr = ptr->next;

    }

    if (ptr == NULL) {
        return KEY_NOT_FINDED_ER; //element wasn`t finded
    }

    if (prev == ptr) {
        table->ks = ptr->next;
    } else {
        prev->next = ptr->next;
    }

    return OK_ER;

}

void free_node(Key_Space *node) {

    free(node->info);
    free(node);

}

void free_table(Table *table) {

    Key_Space *ptr = table->ks;
    Key_Space *next = table->ks;

    while (ptr != NULL) {
        next = ptr->next;
        free_node(ptr);
        ptr = next;
    }

    free(table);

}

void output_node(const Key_Space *node) {

    printf(" %10u | %10u | %s\n", node->key, node->par, node->info); 

}

void output_table(const Table *table) {

    printf("\n№  | Key        | Par        | Info\n");

    Key_Space * ptr = table->ks;
    int ind = 0;

    while (ptr != NULL) {

        printf("%3d|", ind);
        output_node(ptr);
        ptr = ptr->next;

        ind += 1;
    }

    printf("\n");

}

Errors read_txt(Table *table, const char *file_name) {

    char *str = NULL;
    Key_Space *node = NULL;
    FILE *file = fopen(file_name, "r");
    if (file == NULL) {
        return READ_FILE_ER;
    }

    str = file_readline(file);

    while (str != NULL) {

        node = data_proc(str);
        free(str);
        if (node == NULL) {
            continue;
        }

        if (find_node_key(table->ks, node->key) != NULL) {
            free_node(node);
            str = file_readline(file);
            continue;
        }

        if (find_node_key(table->ks, node->par) == NULL && node->par != 0) {
            free_node(node);
            str = file_readline(file);
            continue;
        }

        add_node(table, node);

        str = file_readline(file);
    }

    fclose(file);

    return OK_ER;

}

Key_Space *data_proc(char *str) {

    char *ptr = strtok(str, SPACES);
    if (ptr == NULL) {
        return NULL;
    }

    int key = 0, par = 0, tmp = 0;
    char *info = NULL;
    Key_Space *node = NULL;

    key = atoi(ptr);
    if (key <= 0) {
        return NULL;
    }

    ptr = strtok(NULL, SPACES);
    if (ptr == NULL) {
        return NULL;
    }

    par = atoi(ptr);
    if (par < 0) {
        return NULL;
    }

    ptr = strtok(NULL, SPACES);
    if (ptr == NULL) {
        return NULL;
    }

    info = strdup(ptr);
    if (info == NULL) {
        return NULL;
    }

    node = new_node();
    if (node == NULL) {
        free(info);
        return NULL;
    }

    tmp = fill_node((unsigned int) key, (unsigned int) par, info, node);
    if (tmp != 0) {
        free(info);
        free(node);
        return NULL;
    }

    free(info);

    return node;

}

void error_proc(int *tmp) {

    switch (*tmp) {
        case EOF:
            printf("End of file\n");
            break;

        case INPUT_ER:
            printf("ERROR_INPUT\n");
            break;

        case ALLOCATION_MEMORY_ER:
            printf("ALLOCATION_MEMORY_ER\n");
            break;

        case DOUBLE_KEY_ER:
            printf("This key already exists in the table\n");
            *tmp = 0;
            break;

        case PAR_ER:
            printf("Parent key not found in the table\n");
            *tmp = 0;
            break;

        case KEY_NOT_FINDED_ER:
            printf("Key not found in the table\n");
            *tmp = 0;
            break;

        case IS_PAR_ER:
            printf("This element is parent\n");
            *tmp = 0;
            break;

        case READ_FILE_ER:
            printf("Error of readinf file\n");
            *tmp = 0;
            break;

    }
}

