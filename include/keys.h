#ifndef KEYS_H
#define KEYS_H

#include <stddef.h>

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

size_t decode_key(const unsigned char *bytes, size_t size, int *key);

#endif