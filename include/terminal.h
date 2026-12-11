#ifndef TERMINAL_H
#define TERMINAL_H

#include <stddef.h>

int terminal_start(void);
void terminal_restore(void);
int terminal_write(const char *text, size_t size);

#endif
