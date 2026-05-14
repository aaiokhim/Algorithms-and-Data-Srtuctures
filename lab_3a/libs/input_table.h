#ifndef input_table_h
#define input_table_h

#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#include "lib.h"

#define ENTER "\n"
#define SPACES " \t"

int get_key(unsigned int *key);
int get_par(unsigned int *par);
int get_info(char **info);
char *my_readline(const char *prompt);
char *file_readline(FILE *file);

#endif
