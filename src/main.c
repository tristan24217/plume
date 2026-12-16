#include <stdio.h>
#include <stdlib.h>
#include "editor.h"
#include "keys.h"
#include "screen.h"
#include "terminal.h"

static t_size current_size(void) {
    t_size size;

    if (terminal_get_size(&size) == -1) {
        size = (t_size){.rows = 24, .cols = 80};
    }
    return size;
}

static int same_size(t_size a, t_size b) {
    return a.rows == b.rows && a.cols == b.cols;
}

static void release(t_editor *editor, t_output *out) {
    lines_free(&editor->lines);
    output_free(out);
}

static int fail(const char *message, t_editor *editor, t_output *out) {
    release(editor, out);
    terminal_restore();
    perror(message);
    return EXIT_FAILURE;
}

int main(void) {
    t_editor editor = {.path = NULL};
    t_output out;

    lines_init(&editor.lines);
    output_init(&out);
    if (terminal_start() == -1) {
        return fail("plume: impossible de préparer le terminal", &editor, &out);
    }
    t_size size = current_size();
    t_input input = {.size = 0};
    int key = 0;
    int redraw = 1;
    while (key != CTRL('q')) {
        if (redraw) {
            screen_draw(&out, &editor);
            output_flush(&out);
        }
        int status = read_key(&input, &key);
        if (status == -1) {
            return fail("plume: lecture du clavier", &editor, &out);
        }
        t_size new_size = current_size();
        redraw = status == 1 || !same_size(size, new_size);
        editor.size = new_size;
    }
    release(&editor, &out);
    return EXIT_SUCCESS;
}
