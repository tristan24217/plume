#include <errno.h>
#include <signal.h>
#include <stdlib.h>
#include <termios.h>
#include <unistd.h>
#include "terminal.h"

#define ENTER_ALT_SCREEN "\x1b[?1049h\x1b[H"
#define LEAVE_ALT_SCREEN "\x1b[?25h\x1b[?1049l"

typedef struct s_original {
    struct termios settings;
    volatile sig_atomic_t raw_enabled;
} t_original;

static t_original g_original;

int terminal_write(const char *text, size_t size) {
    while (size > 0) {
        ssize_t written = write(STDOUT_FILENO, text, size);
        if (written < 0 && errno == EINTR) {
            continue;
        }
        if (written < 0) {
            return -1;
        }
        text += written;
        size -= (size_t)written;
    }
    return 0;
}

void terminal_restore(void) {
    if (!g_original.raw_enabled) {
        return;
    }
    terminal_write(LEAVE_ALT_SCREEN, sizeof(LEAVE_ALT_SCREEN) - 1);
    tcsetattr(STDIN_FILENO, TCSAFLUSH, &g_original.settings);
    g_original.raw_enabled = 0;
}

static void prepare_raw_mode(struct termios *raw) {
    raw->c_iflag &= ~(BRKINT | ICRNL | INPCK | ISTRIP | IXON);
    raw->c_oflag &= ~(OPOST);
    raw->c_cflag &= ~(CSIZE | PARENB);
    raw->c_cflag |= CS8;
    raw->c_lflag &= ~(ECHO | ICANON | IEXTEN | ISIG);
    raw->c_cc[VMIN] = 0;
    raw->c_cc[VTIME] = 1;
}

int terminal_start(void) {
    if (!isatty(STDIN_FILENO) || !isatty(STDOUT_FILENO)) {
        return -1;
    }
    if (tcgetattr(STDIN_FILENO, &g_original.settings) == -1) {
        return -1;
    }
    if (atexit(terminal_restore) != 0 || terminal_catch_signals() == -1) {
        return -1;
    }
    struct termios raw = g_original.settings;
    prepare_raw_mode(&raw);
    g_original.raw_enabled = 1;
    if (tcsetattr(STDIN_FILENO, TCSAFLUSH, &raw) == -1) {
        g_original.raw_enabled = 0;
        return -1;
    }
    return terminal_write(ENTER_ALT_SCREEN, sizeof(ENTER_ALT_SCREEN) - 1);
}
