#include "editor.h"
#include "keys.h"

static size_t line_length(const t_editor *editor, size_t row) {
    if (row >= editor->lines.count) {
        return 0;
    }
    return editor->lines.items[row].length;
}

static void move_left(t_editor *editor) {
    t_position *cursor = &editor->cursor;

    if (cursor->col > 0) {
        cursor->col--;
    } else if (cursor->row > 0) {
        cursor->row--;
        cursor->col = line_length(editor, cursor->row);
    }
}

static void move_right(t_editor *editor) {
    t_position *cursor = &editor->cursor;

    if (cursor->col < line_length(editor, cursor->row)) {
        cursor->col++;
    } else if (cursor->row + 1 < editor->lines.count) {
        cursor->row++;
        cursor->col = 0;
    }
}

static void move_page(t_editor *editor, int key) {
    t_position *cursor = &editor->cursor;
    size_t rows = (size_t)editor->size.rows;

    if (key == KEY_PAGE_UP) {
        cursor->row = cursor->row > rows ? cursor->row - rows : 0;
    } else if (editor->lines.count > 0) {
        size_t last = editor->lines.count - 1;
        cursor->row = last - cursor->row > rows ? cursor->row + rows : last;
    }
}

void editor_move_cursor(t_editor *editor, int key) {
    t_position *cursor = &editor->cursor;

    if (key == KEY_LEFT) {
        move_left(editor);
    } else if (key == KEY_RIGHT) {
        move_right(editor);
    } else if (key == KEY_UP && cursor->row > 0) {
        cursor->row--;
    } else if (key == KEY_DOWN && cursor->row + 1 < editor->lines.count) {
        cursor->row++;
    } else if (key == KEY_HOME) {
        cursor->col = 0;
    } else if (key == KEY_END) {
        cursor->col = line_length(editor, cursor->row);
    } else if (key == KEY_PAGE_UP || key == KEY_PAGE_DOWN) {
        move_page(editor, key);
    }
    size_t length = line_length(editor, cursor->row);
    if (cursor->col > length) {
        cursor->col = length;
    }
}
