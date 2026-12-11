#include <errno.h>
#include <stdio.h>
#include <stdlib.h>
#include <unistd.h>
#include "terminal.h"

#define CTRL(key) ((key) & 0x1f)

static void print_byte(unsigned char byte) {
    char line[64];
    int size;

    if (byte < 32 || byte == 127) {
        size = snprintf(line, sizeof(line), "%3d  (Ctrl-%c)\r\n", byte, (byte + 64) & 0x7f);
    } else if (byte > 127) {
        size = snprintf(line, sizeof(line), "%3d  (octet UTF-8)\r\n", byte);
    } else {
        size = snprintf(line, sizeof(line), "%3d  '%c'\r\n", byte, byte);
    }
    terminal_write(line, (size_t)size);
}

static int fail(const char *message) {
    terminal_restore();
    perror(message);
    return EXIT_FAILURE;
}

int main(void) {
    if (terminal_start() == -1) {
        return fail("plume: impossible de préparer le terminal");
    }
    unsigned char byte = 0;
    while (byte != CTRL('q')) {
        ssize_t nread = read(STDIN_FILENO, &byte, 1);
        if (nread == -1 && errno != EINTR && errno != EAGAIN) {
            return fail("plume: lecture du clavier");
        }
        if (nread == 1) {
            print_byte(byte);
        }
    }
    return EXIT_SUCCESS;
}
