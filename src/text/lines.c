#include <stdint.h>
#include <stdlib.h>
#include <string.h>
#include "lines.h"

#define LINES_MIN_CAPACITY 16

void lines_init(t_lines *lines) {
    lines->items = NULL;
    lines->count = 0;
    lines->capacity = 0;
}

static int make_room(t_lines *lines) {
    if (lines->count < lines->capacity) {
        return 0;
    }
    size_t capacity = LINES_MIN_CAPACITY;
    if (lines->capacity > 0) {
        capacity = lines->capacity * 2;
    }
    if (capacity > SIZE_MAX / sizeof(t_line)) {
        return -1;
    }
    t_line *items = realloc(lines->items, capacity * sizeof(t_line));
    if (items == NULL) {
        return -1;
    }
    lines->items = items;
    lines->capacity = capacity;
    return 0;
}

int lines_append(t_lines *lines, const char *chars, size_t length) {
    if (length == SIZE_MAX || make_room(lines) == -1) {
        return -1;
    }
    char *copy = malloc(length + 1);
    if (copy == NULL) {
        return -1;
    }
    if (length > 0) {
        memcpy(copy, chars, length);
    }
    copy[length] = '\0';
    lines->items[lines->count] = (t_line){.chars = copy, .length = length};
    lines->count++;
    return 0;
}

int lines_split(t_lines *lines, const char *text, size_t size) {
    size_t start = 0;

    while (start < size) {
        const char *newline = memchr(text + start, '\n', size - start);
        size_t end = size;
        if (newline != NULL) {
            end = (size_t)(newline - text);
        }
        size_t length = end - start;
        if (newline != NULL && length > 0 && text[end - 1] == '\r') {
            length--;
        }
        if (lines_append(lines, text + start, length) == -1) {
            return -1;
        }
        start = end + 1;
    }
    return 0;
}

void lines_free(t_lines *lines) {
    for (size_t i = 0; i < lines->count; i++) {
        free(lines->items[i].chars);
    }
    free(lines->items);
    lines_init(lines);
}
