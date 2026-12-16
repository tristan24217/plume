#include <stdarg.h>
#include <stdio.h>
#include <stdint.h>
#include <stdlib.h>
#include <string.h>
#include "output.h"
#include "terminal.h"

#define OUTPUT_MIN_CAPACITY 1024

void output_init(t_output *out) {
    out->data = NULL;
    out->size = 0;
    out->capacity = 0;
    out->failed = 0;
}

static size_t grown_capacity(size_t capacity, size_t needed) {
    if (capacity == 0) {
        capacity = OUTPUT_MIN_CAPACITY;
    }
    while (capacity < needed) {
        if (capacity > SIZE_MAX / 2) {
            return needed;
        }
        capacity *= 2;
    }
    return capacity;
}

static int reserve(t_output *out, size_t extra) {
    if (extra > SIZE_MAX - out->size) {
        return -1;
    }
    size_t needed = out->size + extra;
    if (needed <= out->capacity) {
        return 0;
    }
    size_t capacity = grown_capacity(out->capacity, needed);
    char *data = realloc(out->data, capacity);
    if (data == NULL) {
        return -1;
    }
    out->data = data;
    out->capacity = capacity;
    return 0;
}

int output_append(t_output *out, const char *text, size_t length) {
    if (out->failed) {
        return -1;
    }
    if (length == 0) {
        return 0;
    }
    if (reserve(out, length) == -1) {
        out->failed = 1;
        return -1;
    }
    memcpy(out->data + out->size, text, length);
    out->size += length;
    return 0;
}

int output_append_str(t_output *out, const char *text) {
    return output_append(out, text, strlen(text));
}

int output_appendf(t_output *out, const char *format, ...) {
    va_list args;

    if (out->failed) {
        return -1;
    }
    va_start(args, format);
    int length = vsnprintf(NULL, 0, format, args);
    va_end(args);
    if (length < 0 || reserve(out, (size_t)length + 1) == -1) {
        out->failed = 1;
        return -1;
    }
    va_start(args, format);
    vsnprintf(out->data + out->size, (size_t)length + 1, format, args);
    va_end(args);
    out->size += (size_t)length;
    return 0;
}

int output_flush(t_output *out) {
    int result = -1;

    if (!out->failed) {
        result = terminal_write(out->data, out->size);
    }
    out->size = 0;
    out->failed = 0;
    return result;
}

void output_free(t_output *out) {
    free(out->data);
    output_init(out);
}
