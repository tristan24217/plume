#ifndef KEYS_H
#define KEYS_H

#include <stddef.h>

#define CTRL(key) ((key) & 0x1f)
#define INPUT_CAPACITY 64

enum e_key {
    KEY_ENTER = 13,
    KEY_ESCAPE = 27,
    KEY_BACKSPACE = 127,
    KEY_UP = 0x110000,
    KEY_DOWN,
    KEY_RIGHT,
    KEY_LEFT,
    KEY_HOME,
    KEY_END,
    KEY_PAGE_UP,
    KEY_PAGE_DOWN,
    KEY_DELETE,
    KEY_UNKNOWN
};

typedef struct s_input {
    unsigned char bytes[INPUT_CAPACITY];
    size_t size;
} t_input;

size_t decode_key(const unsigned char *bytes, size_t size, int *key);
int read_key(t_input *input, int *key);

#endif
