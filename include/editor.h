#ifndef EDITOR_H
#define EDITOR_H

#include "lines.h"
#include "terminal.h"

typedef struct s_editor {
    t_lines lines;
    const char *path;
    t_size size;
} t_editor;

#endif
