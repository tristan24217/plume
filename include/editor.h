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
    size_t row_offset;
} t_editor;

void editor_move_cursor(t_editor *editor, int key);
int editor_update(t_editor *editor, int status, int key, t_size size);

#endif
