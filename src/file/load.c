#include <errno.h>
#include <fcntl.h>
#include <stdint.h>
#include <stdlib.h>
#include <unistd.h>
#include "file.h"

#define READ_MIN_CAPACITY 4096

static int make_room(char **data, size_t *capacity) {
    size_t new_capacity = READ_MIN_CAPACITY;

    if (*capacity > 0) {
        if (*capacity > SIZE_MAX / 2) {
            errno = EFBIG;
            return -1;
        }
        new_capacity = *capacity * 2;
    }
    char *grown = realloc(*data, new_capacity);
    if (grown == NULL) {
        return -1;
    }
    *data = grown;
    *capacity = new_capacity;
    return 0;
}

static int read_all(int fd, char **data, size_t *size) {
    size_t capacity = 0;

    for (;;) {
        if (*size == capacity && make_room(data, &capacity) == -1) {
            return -1;
        }
        ssize_t nread = read(fd, *data + *size, capacity - *size);
        if (nread < 0 && errno == EINTR) {
            continue;
        }
        if (nread < 0) {
            return -1;
        }
        if (nread == 0) {
            return 0;
        }
        *size += (size_t)nread;
    }
}

int file_load(const char *path, t_lines *lines) {
    int fd = open(path, O_RDONLY);
    if (fd == -1) {
        return -1;
    }
    char *data = NULL;
    size_t size = 0;
    int result = read_all(fd, &data, &size);
    int saved_errno = errno;
    close(fd);
    if (result == 0) {
        result = lines_split(lines, data, size);
        saved_errno = errno;
    }
    free(data);
    errno = saved_errno;
    return result;
}
