#ifndef node_h
#define node_h

#include <stdio.h>
#include <stdlib.h>

#include "table.h"

typedef struct Key_Space {
    unsigned int key;
    unsigned int par;
    char *info;
    struct Key_Space *next;
} Key_Space;

struct _table {
    Key_Space *ks;
};

Key_Space *new_node();
Errors fill_node(unsigned int key, unsigned int par, const char *info, Key_Space *node);
Key_Space *find_node_key(Key_Space *head, unsigned int key);
Key_Space *find_node_par(Key_Space *head, unsigned int par);
void add_node(Table *table, Key_Space *node);
Errors remove_node(Table *table, unsigned int key);
void free_node(Key_Space *node);
void output_node(const Key_Space *node);
Key_Space *data_proc(char *str);

#endif


