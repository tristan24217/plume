#include <stdio.h>
#include <stdlib.h>
#include "keys.h"
#include "screen.h"
#include "terminal.h"

static int fail(const char *message, t_output *out) {
    output_free(out);
    terminal_restore();
    perror(message);
    return EXIT_FAILURE;
}

int main(void) {
    t_output out;

    output_init(&out);
    if (terminal_start() == -1) {
        return fail("plume: impossible de préparer le terminal", &out);
    }
    t_size size;
    if (terminal_get_size(&size) == -1) {
        size = (t_size){.rows = 24, .cols = 80};
    }
    t_input input = {.size = 0};
    int key = 0;
    int status = 1;
    while (key != CTRL('q')) {
        if (status == 1) {
            screen_draw(&out, size);
            output_flush(&out);
        }
        status = read_key(&input, &key);
        if (status == -1) {
            return fail("plume: lecture du clavier", &out);
        }
    }
    output_free(&out);
    return EXIT_SUCCESS;
}
