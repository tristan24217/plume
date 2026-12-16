#ifndef LINES_H
#define LINES_H

#include <stddef.h>

typedef struct s_line {
    char *chars;
    size_t length;
} t_line;

typedef struct s_lines {
    t_line *items;
    size_t count;
    size_t capacity;
} t_lines;

void lines_init(t_lines *lines);
int lines_append(t_lines *lines, const char *chars, size_t length);
int lines_split(t_lines *lines, const char *text, size_t size);
void lines_free(t_lines *lines);

#endif
