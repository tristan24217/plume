#include "editor.h"

static int same_size(t_size a, t_size b) {
    return a.rows == b.rows && a.cols == b.cols;
}

int editor_update(t_editor *editor, int status, int key, t_size size) {
    int redraw = status == 1 || !same_size(editor->size, size);

    editor->size = size;
    if (status == 1) {
        editor_move_cursor(editor, key);
    }
    return redraw;
}
