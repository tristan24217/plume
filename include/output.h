#ifndef OUTPUT_H
#define OUTPUT_H

#include <stddef.h>

typedef struct s_output {
    char *data;
    size_t size;
    size_t capacity;
    int failed;
} t_output;

void output_init(t_output *out);
int output_append(t_output *out, const char *text, size_t length);
int output_append_str(t_output *out, const char *text);
int output_appendf(t_output *out, const char *format, ...) __attribute__((format(printf, 2, 3)));
int output_flush(t_output *out);
void output_free(t_output *out);

#endif
