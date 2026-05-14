#ifndef table_h
#define table_h

//#include <stdio.h>
//#include <stdlib.h>

typedef struct _table Table;

typedef enum Errors_ {
    END_OF_FILE = -1,
    OK_ER,
    INPUT_ER,
    ALLOCATION_MEMORY_ER,
    DOUBLE_KEY_ER,
    PAR_ER,
    KEY_NOT_FINDED_ER,
    IS_PAR_ER,
    READ_FILE_ER,
} Errors;


Table *new_table();
Errors find_element(const Table *table, Table *copy, unsigned int key);
Errors find_kids(const Table *table, Table *copy, unsigned int par);
Errors add_element(Table *table, unsigned int key, unsigned int par, const char *info);
Errors remove_kids(Table *table, unsigned int key);
Errors remove_element(Table *table, unsigned int key);
void free_table(Table *table);
void output_table(const Table *table);
Errors read_txt(Table *table, const char *file_name);
void error_proc(int *tmp);
 
#endif

