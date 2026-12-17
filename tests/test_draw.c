#include <string.h>
#include "test.h"
#include "screen.h"

#define BEGIN "\x1b[?25l\x1b[H"
#define END "\x1b[1;1H\x1b[?25h"
#define EMPTY_ROW "~\x1b[K"
#define WELCOME_ROW "~ plume 0.1.0-dev\x1b[K"
#define NL "\r\n"

static int draws(t_size size, const char *expected) {
    t_editor editor = {.path = NULL, .size = size};
    t_output out;

    lines_init(&editor.lines);
    output_init(&out);
    screen_draw(&out, &editor);
    size_t length = strlen(expected);
    int same = out.size == length && memcmp(out.data, expected, length) == 0;
    output_free(&out);
    return same;
}

static void test_layout(t_report *r) {
    const char *five_rows = BEGIN EMPTY_ROW NL WELCOME_ROW NL EMPTY_ROW NL EMPTY_ROW NL EMPTY_ROW END;

    CHECK(r, draws((t_size){.rows = 5, .cols = 20}, five_rows));
    CHECK(r, draws((t_size){.rows = 1, .cols = 20}, BEGIN WELCOME_ROW END));
}

static void test_narrow(t_report *r) {
    CHECK(r, draws((t_size){.rows = 1, .cols = 15}, BEGIN "plume 0.1.0-dev\x1b[K" END));
    CHECK(r, draws((t_size){.rows = 1, .cols = 10}, BEGIN "plume 0.1.\x1b[K" END));
    CHECK(r, draws((t_size){.rows = 1, .cols = 17}, BEGIN "~plume 0.1.0-dev\x1b[K" END));
}

static int draws_file(t_size size, const char *text, size_t text_size, const char *expected) {
    t_editor editor = {.path = "fichier.c", .size = size};
    t_output out;

    lines_init(&editor.lines);
    output_init(&out);
    lines_split(&editor.lines, text, text_size);
    screen_draw(&out, &editor);
    size_t length = strlen(expected);
    int same = out.size == length && memcmp(out.data, expected, length) == 0;
    output_free(&out);
    lines_free(&editor.lines);
    return same;
}

#define DRAWS_FILE(size, text, expected) draws_file(size, text, sizeof(text) - 1, expected)

static void test_file_lines(t_report *r) {
    t_size size = {.rows = 4, .cols = 10};

    CHECK(r, DRAWS_FILE(size, "int a;\nint b;\n", BEGIN "int a;\x1b[K" NL "int b;\x1b[K" NL EMPTY_ROW NL EMPTY_ROW END));
    CHECK(r, DRAWS_FILE(size, "", BEGIN EMPTY_ROW NL EMPTY_ROW NL EMPTY_ROW NL EMPTY_ROW END));
    CHECK(r, DRAWS_FILE(size, "0123456789abc\n\n", BEGIN "0123456789\x1b[K" NL "\x1b[K" NL EMPTY_ROW NL EMPTY_ROW END));
    CHECK(r, DRAWS_FILE(size, "a\tb\x1b[2Jc\x7f", BEGIN "a?b?[2Jc?\x1b[K" NL EMPTY_ROW NL EMPTY_ROW NL EMPTY_ROW END));
}

static void test_more_lines_than_rows(t_report *r) {
    t_size size = {.rows = 2, .cols = 10};

    CHECK(r, DRAWS_FILE(size, "un\ndeux\ntrois\n", BEGIN "un\x1b[K" NL "deux\x1b[K" END));
}

static void test_cursor_position(t_report *r) {
    t_editor editor = {.path = "fichier.c", .size = {.rows = 1, .cols = 10}, .cursor = {.row = 2, .col = 5}};
    t_output out;

    lines_init(&editor.lines);
    output_init(&out);
    screen_draw(&out, &editor);
    const char *expected = BEGIN EMPTY_ROW "\x1b[3;6H\x1b[?25h";
    CHECK(r, out.size == strlen(expected) && memcmp(out.data, expected, out.size) == 0);
    output_free(&out);
}

static void test_scrolled(t_report *r) {
    t_editor editor = {.path = "fichier.c", .size = {.rows = 2, .cols = 10}, .cursor = {.row = 3, .col = 1}, .row_offset = 2};
    t_output out;
    const char text[] = "un\ndeux\ntrois\nquatre\n";

    lines_init(&editor.lines);
    output_init(&out);
    lines_split(&editor.lines, text, sizeof(text) - 1);
    screen_draw(&out, &editor);
    const char *expected = BEGIN "trois\x1b[K" NL "quatre\x1b[K\x1b[2;2H\x1b[?25h";
    CHECK(r, out.size == strlen(expected) && memcmp(out.data, expected, out.size) == 0);
    output_free(&out);
    lines_free(&editor.lines);
}

void test_draw(t_report *report) {
    test_layout(report);
    test_narrow(report);
    test_file_lines(report);
    test_more_lines_than_rows(report);
    test_cursor_position(report);
    test_scrolled(report);
}
