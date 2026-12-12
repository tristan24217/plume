#include <string.h>
#include "test.h"
#include "keys.h"

#define ESC "\033"

static int decodes(const char *sequence, int expected_key, size_t expected_size) {
    int key = -1;
    size_t size = decode_key((const unsigned char *)sequence, strlen(sequence), &key);

    if (size != expected_size) {
        return 0;
    }
    return size == 0 || key == expected_key;
}

static void test_single_bytes(t_report *r) {
    CHECK(r, decodes("", 0, 0));
    CHECK(r, decodes("a", 'a', 1));
    CHECK(r, decodes("ab", 'a', 1));
    CHECK(r, decodes("\r", KEY_ENTER, 1));
    CHECK(r, decodes("\x11", 17, 1));
    CHECK(r, decodes("\x7f", KEY_BACKSPACE, 1));
    CHECK(r, decodes("\xc3\xa9", 0xc3, 1));
}

static void test_escape(t_report *r) {
    CHECK(r, decodes(ESC, 0, 0));
    CHECK(r, decodes(ESC "x", KEY_ESCAPE, 1));
    CHECK(r, decodes(ESC ESC "[A", KEY_ESCAPE, 1));
}

static void test_letters(t_report *r) {
    CHECK(r, decodes(ESC "[A", KEY_UP, 3));
    CHECK(r, decodes(ESC "[B", KEY_DOWN, 3));
    CHECK(r, decodes(ESC "[C", KEY_RIGHT, 3));
    CHECK(r, decodes(ESC "[D", KEY_LEFT, 3));
    CHECK(r, decodes(ESC "[H", KEY_HOME, 3));
    CHECK(r, decodes(ESC "[F", KEY_END, 3));
    CHECK(r, decodes(ESC "OA", KEY_UP, 3));
    CHECK(r, decodes(ESC "OH", KEY_HOME, 3));
    CHECK(r, decodes(ESC "OF", KEY_END, 3));
    CHECK(r, decodes(ESC "[1;5C", KEY_RIGHT, 6));
    CHECK(r, decodes(ESC "[A" ESC "[B", KEY_UP, 3));
}

static void test_tildes(t_report *r) {
    CHECK(r, decodes(ESC "[1~", KEY_HOME, 4));
    CHECK(r, decodes(ESC "[7~", KEY_HOME, 4));
    CHECK(r, decodes(ESC "[4~", KEY_END, 4));
    CHECK(r, decodes(ESC "[8~", KEY_END, 4));
    CHECK(r, decodes(ESC "[3~", KEY_DELETE, 4));
    CHECK(r, decodes(ESC "[5~", KEY_PAGE_UP, 4));
    CHECK(r, decodes(ESC "[6~", KEY_PAGE_DOWN, 4));
    CHECK(r, decodes(ESC "[3;2~", KEY_DELETE, 6));
    CHECK(r, decodes(ESC "[2~", KEY_UNKNOWN, 4));
    CHECK(r, decodes(ESC "[15~", KEY_UNKNOWN, 5));
    CHECK(r, decodes(ESC "[99999999999~", KEY_UNKNOWN, 14));
}

static void test_incomplete_and_unknown(t_report *r) {
    CHECK(r, decodes(ESC "[", 0, 0));
    CHECK(r, decodes(ESC "O", 0, 0));
    CHECK(r, decodes(ESC "[3", 0, 0));
    CHECK(r, decodes(ESC "[1;5", 0, 0));
    CHECK(r, decodes(ESC "[<0;12;5M", KEY_UNKNOWN, 10));
    CHECK(r, decodes(ESC "[\x01", KEY_UNKNOWN, 2));
    CHECK(r, decodes(ESC "OZ", KEY_UNKNOWN, 3));
}

void test_decode(t_report *report) {
    test_single_bytes(report);
    test_escape(report);
    test_letters(report);
    test_tildes(report);
    test_incomplete_and_unknown(report);
}
