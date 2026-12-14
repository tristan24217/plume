#ifndef TERMINAL_H
#define TERMINAL_H

#include <stddef.h>

typedef struct s_size {
    int rows;
    int cols;
} t_size;

int terminal_start(void);
void terminal_restore(void);
int terminal_write(const char *text, size_t size);
int terminal_catch_signals(void);
int terminal_get_size(t_size *size);

#endif
