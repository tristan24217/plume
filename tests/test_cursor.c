#include "test.h"
#include "editor.h"
#include "keys.h"

#define TEXT "abc\n\nhello world\nxy"

static int moves(size_t row, size_t col, int key, size_t expected_row, size_t expected_col) {
    t_editor editor = {.path = "fichier.c", .cursor = {.row = row, .col = col}};

    lines_init(&editor.lines);
    lines_split(&editor.lines, TEXT, sizeof(TEXT) - 1);
    editor_move_cursor(&editor, key);
    lines_free(&editor.lines);
    return editor.cursor.row == expected_row && editor.cursor.col == expected_col;
}

static void test_horizontal(t_report *r) {
    CHECK(r, moves(0, 0, KEY_RIGHT, 0, 1));
    CHECK(r, moves(0, 1, KEY_LEFT, 0, 0));
    CHECK(r, moves(0, 0, KEY_LEFT, 0, 0));
    CHECK(r, moves(0, 3, KEY_RIGHT, 1, 0));
    CHECK(r, moves(1, 0, KEY_RIGHT, 2, 0));
    CHECK(r, moves(1, 0, KEY_LEFT, 0, 3));
    CHECK(r, moves(3, 2, KEY_RIGHT, 3, 2));
    CHECK(r, moves(2, 4, KEY_HOME, 2, 0));
    CHECK(r, moves(2, 4, KEY_END, 2, 11));
}

static void test_vertical(t_report *r) {
    CHECK(r, moves(0, 2, KEY_DOWN, 1, 0));
    CHECK(r, moves(2, 11, KEY_UP, 1, 0));
    CHECK(r, moves(2, 11, KEY_DOWN, 3, 2));
    CHECK(r, moves(0, 2, KEY_UP, 0, 2));
    CHECK(r, moves(3, 1, KEY_DOWN, 3, 1));
    CHECK(r, moves(3, 1, KEY_UP, 2, 1));
}

static void test_other_keys(t_report *r) {
    CHECK(r, moves(2, 4, 'a', 2, 4));
    CHECK(r, moves(2, 4, KEY_DELETE, 2, 4));
}

static void test_empty_document(t_report *r) {
    t_editor editor = {.path = "nouveau.c"};
    const int keys[] = {KEY_RIGHT, KEY_DOWN, KEY_END, KEY_LEFT, KEY_UP};
    int stays = 1;

    lines_init(&editor.lines);
    for (size_t i = 0; i < sizeof(keys) / sizeof(keys[0]); i++) {
        editor_move_cursor(&editor, keys[i]);
        stays = stays && editor.cursor.row == 0 && editor.cursor.col == 0;
    }
    CHECK(r, stays);
}

void test_cursor(t_report *report) {
    test_horizontal(report);
    test_vertical(report);
    test_other_keys(report);
    test_empty_document(report);
}
