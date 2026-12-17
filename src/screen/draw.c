#include <string.h>
#include "screen.h"

#define HIDE_CURSOR "\x1b[?25l"
#define SHOW_CURSOR "\x1b[?25h"
#define CURSOR_HOME "\x1b[H"
#define CLEAR_LINE "\x1b[K"
#define WELCOME "plume " PLUME_VERSION

static void draw_welcome(t_output *out, int cols) {
    int length = (int)strlen(WELCOME);

    if (length > cols) {
        length = cols;
    }
    int padding = (cols - length) / 2;
    if (padding > 0) {
        output_append_str(out, "~");
        padding--;
    }
    for (int i = 0; i < padding; i++) {
        output_append_str(out, " ");
    }
    output_append(out, WELCOME, (size_t)length);
}

static void draw_line(t_output *out, const t_line *line, int cols) {
    size_t length = line->length;

    if (length > (size_t)cols) {
        length = (size_t)cols;
    }
    for (size_t i = 0; i < length; i++) {
        unsigned char byte = (unsigned char)line->chars[i];
        if (byte < 32 || byte == 127) {
            output_append_str(out, "?");
        } else {
            output_append(out, &line->chars[i], 1);
        }
    }
}

static void draw_rows(t_output *out, const t_editor *editor) {
    t_size size = editor->size;

    for (int row = 0; row < size.rows; row++) {
        size_t index = (size_t)row + editor->row_offset;
        if (index < editor->lines.count) {
            draw_line(out, &editor->lines.items[index], size.cols);
        } else if (editor->path == NULL && row == size.rows / 3) {
            draw_welcome(out, size.cols);
        } else {
            output_append_str(out, "~");
        }
        output_append_str(out, CLEAR_LINE);
        if (row < size.rows - 1) {
            output_append_str(out, "\r\n");
        }
    }
}

void screen_draw(t_output *out, const t_editor *editor) {
    output_append_str(out, HIDE_CURSOR CURSOR_HOME);
    draw_rows(out, editor);
    output_appendf(out, "\x1b[%zu;%zuH", editor->cursor.row - editor->row_offset + 1, editor->cursor.col + 1);
    output_append_str(out, SHOW_CURSOR);
}
