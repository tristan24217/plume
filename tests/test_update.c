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

static void press(t_editor *editor, int key, int times) {
    for (int i = 0; i < times; i++) {
        editor_update(editor, 1, key, editor->size);
    }
}

static void test_scroll(t_report *r) {
    t_editor editor = {.path = "fichier.c", .size = {.rows = 3, .cols = 40}};

    lines_init(&editor.lines);
    for (int i = 0; i < 10; i++) {
        lines_append(&editor.lines, "ligne", 5);
    }
    press(&editor, KEY_DOWN, 2);
    CHECK(r, editor.cursor.row == 2 && editor.row_offset == 0);
    press(&editor, KEY_DOWN, 1);
    CHECK(r, editor.cursor.row == 3 && editor.row_offset == 1);
    press(&editor, KEY_DOWN, 20);
    CHECK(r, editor.cursor.row == 9 && editor.row_offset == 7);
    press(&editor, KEY_UP, 2);
    CHECK(r, editor.cursor.row == 7 && editor.row_offset == 7);
    press(&editor, KEY_UP, 1);
    CHECK(r, editor.cursor.row == 6 && editor.row_offset == 6);
    editor_update(&editor, 0, 0, (t_size){.rows = 1, .cols = 40});
    CHECK(r, editor.cursor.row == 6 && editor.row_offset == 6);
    press(&editor, KEY_DOWN, 1);
    CHECK(r, editor.cursor.row == 7 && editor.row_offset == 7);
    lines_free(&editor.lines);
}

static void test_scroll_after_shrink(t_report *r) {
    t_editor editor = {.path = "fichier.c", .size = {.rows = 10, .cols = 40}};

    lines_init(&editor.lines);
    for (int i = 0; i < 10; i++) {
        lines_append(&editor.lines, "ligne", 5);
    }
    press(&editor, KEY_DOWN, 8);
    CHECK(r, editor.cursor.row == 8 && editor.row_offset == 0);
    editor_update(&editor, 0, 0, (t_size){.rows = 4, .cols = 40});
    CHECK(r, editor.row_offset == 5);
    lines_free(&editor.lines);
}

void test_update(t_report *report) {
    test_redraw(report);
    test_keys(report);
    test_scroll(report);
    test_scroll_after_shrink(report);
}
