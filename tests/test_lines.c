#include <stdint.h>
#include <stdio.h>
#include <string.h>
#include "test.h"
#include "lines.h"

#define SPLITS(text, count, expected) splits(text, sizeof(text) - 1, count, expected)

static int line_is(const t_lines *lines, size_t index, const char *chars, size_t length) {
    if (index >= lines->count) {
        return 0;
    }
    const t_line *line = &lines->items[index];
    return line->length == length && memcmp(line->chars, chars, length) == 0 && line->chars[length] == '\0';
}

static void test_append(t_report *r) {
    t_lines lines;

    lines_init(&lines);
    CHECK(r, lines.items == NULL && lines.count == 0 && lines.capacity == 0);
    CHECK(r, lines_append(&lines, "int main(void) {", 16) == 0);
    CHECK(r, lines_append(&lines, "", 0) == 0);
    CHECK(r, lines_append(&lines, NULL, 0) == 0);
    CHECK(r, lines_append(&lines, "a\0b", 3) == 0);
    CHECK(r, lines_append(&lines, "abcdef", 3) == 0);
    CHECK(r, lines.count == 5);
    CHECK(r, line_is(&lines, 0, "int main(void) {", 16));
    CHECK(r, line_is(&lines, 1, "", 0));
    CHECK(r, line_is(&lines, 2, "", 0));
    CHECK(r, line_is(&lines, 3, "a\0b", 3));
    CHECK(r, line_is(&lines, 4, "abc", 3));
    lines_free(&lines);
    CHECK(r, lines.items == NULL && lines.count == 0 && lines.capacity == 0);
}

static void test_growth(t_report *r) {
    t_lines lines;
    char text[32];
    int correct = 1;

    lines_init(&lines);
    for (int i = 0; i < 1000; i++) {
        int length = snprintf(text, sizeof(text), "ligne %d", i);
        lines_append(&lines, text, (size_t)length);
    }
    CHECK(r, lines.count == 1000 && lines.capacity >= lines.count);
    for (int i = 0; i < 1000; i++) {
        int length = snprintf(text, sizeof(text), "ligne %d", i);
        correct = correct && line_is(&lines, (size_t)i, text, (size_t)length);
    }
    CHECK(r, correct);
    lines_free(&lines);
}

static void test_failure(t_report *r) {
    t_lines lines;

    lines_init(&lines);
    lines_append(&lines, "avant", 5);
    CHECK(r, lines_append(&lines, "x", SIZE_MAX) == -1);
    CHECK(r, lines.count == 1 && line_is(&lines, 0, "avant", 5));
    lines_free(&lines);
}

static int splits(const char *text, size_t size, size_t count, const char *const *expected) {
    t_lines lines;
    int same = 1;

    lines_init(&lines);
    if (lines_split(&lines, text, size) == -1 || lines.count != count) {
        same = 0;
    }
    for (size_t i = 0; same && i < count; i++) {
        same = line_is(&lines, i, expected[i], strlen(expected[i]));
    }
    lines_free(&lines);
    return same;
}

static void test_split(t_report *r) {
    const char *const two[] = {"a", "b"};
    const char *const empty[] = {""};
    const char *const blank_middle[] = {"a", "", "b"};
    const char *const lone_cr[] = {"a\rb", "c\r"};

    CHECK(r, SPLITS("", 0, NULL));
    CHECK(r, SPLITS("\n", 1, empty));
    CHECK(r, SPLITS("a\nb\n", 2, two));
    CHECK(r, SPLITS("a\nb", 2, two));
    CHECK(r, SPLITS("a\r\nb\r\n", 2, two));
    CHECK(r, SPLITS("a\r\nb\n", 2, two));
    CHECK(r, SPLITS("\r\n", 1, empty));
    CHECK(r, SPLITS("a\n\nb", 3, blank_middle));
    CHECK(r, SPLITS("a\rb\nc\r", 2, lone_cr));
}

static void test_split_with_zero_byte(t_report *r) {
    t_lines lines;

    lines_init(&lines);
    CHECK(r, lines_split(&lines, "a\0b\nc", sizeof("a\0b\nc") - 1) == 0);
    CHECK(r, lines.count == 2 && line_is(&lines, 0, "a\0b", 3) && line_is(&lines, 1, "c", 1));
    lines_free(&lines);
}

void test_lines(t_report *report) {
    test_append(report);
    test_growth(report);
    test_failure(report);
    test_split(report);
    test_split_with_zero_byte(report);
}
