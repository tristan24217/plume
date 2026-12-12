#include <errno.h>
#include <string.h>
#include <unistd.h>
#include "keys.h"

static ssize_t fill(t_input *input) {
    ssize_t nread;

    if (input->size == INPUT_CAPACITY) {
        return 0;
    }
    do {
        nread = read(STDIN_FILENO, input->bytes + input->size, INPUT_CAPACITY - input->size);
    } while (nread < 0 && errno == EINTR && input->size > 0);
    if (nread < 0 && (errno == EINTR || errno == EAGAIN)) {
        return 0;
    }
    if (nread > 0) {
        input->size += (size_t)nread;
    }
    return nread;
}

static void consume(t_input *input, size_t count) {
    memmove(input->bytes, input->bytes + count, input->size - count);
    input->size -= count;
}

static size_t settle(const t_input *input, int *key) {
    if (input->size == INPUT_CAPACITY) {
        *key = KEY_UNKNOWN;
        return input->size;
    }
    *key = KEY_ESCAPE;
    return 1;
}

int read_key(t_input *input, int *key) {
    for (;;) {
        size_t used = decode_key(input->bytes, input->size, key);
        if (used == 0) {
            ssize_t nread = fill(input);
            if (nread < 0) {
                return -1;
            }
            if (nread > 0) {
                continue;
            }
            if (input->size == 0) {
                return 0;
            }
            used = settle(input, key);
        }
        consume(input, used);
        return 1;
    }
}
