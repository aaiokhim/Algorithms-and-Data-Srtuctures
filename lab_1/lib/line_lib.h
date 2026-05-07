#ifndef line_lib_h
#define line_lib_h

typedef struct Line {
    int num;
    int *line;
} Line;

int line_init(Line *new_line, int el_num);
int line_input(Line *line);
void line_output(const Line *line);
void free_line(Line *line);

#endif
