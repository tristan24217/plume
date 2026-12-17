#include "test.h"
#include "editor.h"
#include "keys.h"

#define TEXT "abc\ndef\n"

static void start(t_editor *editor) {
    *editor = (t_editor){.path = "fichier.c", .size = {.rows = 10, .cols = 40}};
    lines_init(&editor->lines);
    lines_split(&editor->lines, TEXT, sizeof(TEXT) - 1);
}

static void test_redraw(t_report *r) {
    t_editor editor;
    t_size same = {.rows = 10, .cols = 40};
    t_size bigger = {.rows = 12, .cols = 50};

    start(&editor);
    CHECK(r, editor_update(&editor, 0, 0, same) == 0);
    CHECK(r, editor_update(&editor, 1, 'x', same) == 1);
    CHECK(r, editor_update(&editor, 0, 0, bigger) == 1);
    CHECK(r, editor.size.rows == 12 && editor.size.cols == 50);
    CHECK(r, editor_update(&editor, 0, 0, bigger) == 0);
    lines_free(&editor.lines);
}

static void test_keys(t_report *r) {
    t_editor editor;
    t_size size = {.rows = 10, .cols = 40};

    start(&editor);
    editor_update(&editor, 1, KEY_DOWN, size);
    editor_update(&editor, 1, KEY_END, size);
    CHECK(r, editor.cursor.row == 1 && editor.cursor.col == 3);
    editor_update(&editor, 0, KEY_UP, size);
    CHECK(r, editor.cursor.row == 1);
    lines_free(&editor.lines);
}

void test_update(t_report *report) {
    test_redraw(report);
    test_keys(report);
}
