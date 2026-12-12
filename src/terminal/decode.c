#include <string.h>
#include "keys.h"

static int letter_key(unsigned char letter) {
    const char letters[] = "ABCDHF";
    const int keys[] = {KEY_UP, KEY_DOWN, KEY_RIGHT, KEY_LEFT, KEY_HOME, KEY_END};

    if (letter == '\0') {
        return KEY_UNKNOWN;
    }
    const char *found = strchr(letters, letter);
    if (found == NULL) {
        return KEY_UNKNOWN;
    }
    return keys[found - letters];
}

static int tilde_key(const unsigned char *params) {
    const int keys[] = {KEY_UNKNOWN, KEY_HOME, KEY_UNKNOWN, KEY_DELETE, KEY_END, KEY_PAGE_UP, KEY_PAGE_DOWN, KEY_HOME, KEY_END};
    int number = 0;

    while (*params >= '0' && *params <= '9' && number < 100) {
        number = number * 10 + (*params - '0');
        params++;
    }
    if (number >= (int)(sizeof(keys) / sizeof(keys[0]))) {
        return KEY_UNKNOWN;
    }
    return keys[number];
}

static size_t decode_csi(const unsigned char *bytes, size_t size, int *key) {
    size_t i = 2;

    while (i < size && bytes[i] >= 0x30 && bytes[i] <= 0x3f) {
        i++;
    }
    while (i < size && bytes[i] >= 0x20 && bytes[i] <= 0x2f) {
        i++;
    }
    if (i == size) {
        return 0;
    }
    if (bytes[i] < 0x40 || bytes[i] > 0x7e) {
        *key = KEY_UNKNOWN;
        return i;
    }
    if (bytes[i] == '~') {
        *key = tilde_key(bytes + 2);
    } else {
        *key = letter_key(bytes[i]);
    }
    return i + 1;
}

size_t decode_key(const unsigned char *bytes, size_t size, int *key) {
    if (size == 0) {
        return 0;
    }
    if (bytes[0] != KEY_ESCAPE) {
        *key = bytes[0];
        return 1;
    }
    if (size == 1) {
        return 0;
    }
    if (bytes[1] == '[') {
        return decode_csi(bytes, size, key);
    }
    if (bytes[1] != 'O') {
        *key = KEY_ESCAPE;
        return 1;
    }
    if (size == 2) {
        return 0;
    }
    *key = letter_key(bytes[2]);
    return 3;
}