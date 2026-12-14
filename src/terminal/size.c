#include <sys/ioctl.h>
#include <unistd.h>
#include "terminal.h"

int terminal_get_size(t_size *size) {
    struct winsize window;

    if (ioctl(STDOUT_FILENO, TIOCGWINSZ, &window) == -1) {
        return -1;
    }
    if (window.ws_row == 0 || window.ws_col == 0) {
        return -1;
    }
    size->rows = window.ws_row;
    size->cols = window.ws_col;
    return 0;
}
