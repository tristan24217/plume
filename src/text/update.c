#include "editor.h"

static int same_size(t_size a, t_size b) {
    return a.rows == b.rows && a.cols == b.cols;
}

static void scroll(t_editor *editor) {
    size_t rows = (size_t)editor->size.rows;
    size_t row = editor->cursor.row;

    if (rows == 0) {
        return;
    }
    if (row < editor->row_offset) {
        editor->row_offset = row;
    }
    if (row >= editor->row_offset + rows) {
        editor->row_offset = row - rows + 1;
    }
}

int editor_update(t_editor *editor, int status, int key, t_size size) {
    int redraw = status == 1 || !same_size(editor->size, size);

    editor->size = size;
    if (status == 1) {
        editor_move_cursor(editor, key);
    }
    scroll(editor);
    return redraw;
}
