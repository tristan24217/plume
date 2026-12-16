#ifndef EDITOR_H
#define EDITOR_H

#include "lines.h"
#include "terminal.h"

typedef struct s_position {
    size_t row;
    size_t col;
} t_position;

typedef struct s_editor {
    t_lines lines;
    const char *path;
    t_size size;
    t_position cursor;
} t_editor;

#endif
