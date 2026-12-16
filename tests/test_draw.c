#include <string.h>
#include "test.h"
#include "screen.h"

#define BEGIN "\x1b[?25l\x1b[H"
#define END "\x1b[H\x1b[?25h"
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

void test_draw(t_report *report) {
    test_layout(report);
    test_narrow(report);
}
