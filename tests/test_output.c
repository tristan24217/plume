#include <stdint.h>
#include <string.h>
#include "test.h"
#include "output.h"

static int contains(const t_output *out, const char *expected) {
    size_t length = strlen(expected);

    return out->size == length && (length == 0 || memcmp(out->data, expected, length) == 0);
}

static void test_append(t_report *r) {
    t_output out;

    output_init(&out);
    CHECK(r, out.data == NULL && out.size == 0 && out.capacity == 0);
    CHECK(r, output_append(&out, "", 0) == 0);
    CHECK(r, out.data == NULL && out.size == 0);
    CHECK(r, output_append(&out, "abc", 3) == 0);
    CHECK(r, output_append_str(&out, "\x1b[H") == 0);
    CHECK(r, contains(&out, "abc\x1b[H"));
    CHECK(r, output_append(&out, "xyz", 1) == 0);
    CHECK(r, contains(&out, "abc\x1b[Hx"));
    output_free(&out);
    CHECK(r, out.data == NULL && out.size == 0 && out.capacity == 0);
}

static void test_growth(t_report *r) {
    t_output out;
    char chunk[100];
    int correct = 1;

    output_init(&out);
    memset(chunk, '#', sizeof(chunk));
    for (int i = 0; i < 1000; i++) {
        chunk[0] = (char)('a' + i % 26);
        output_append(&out, chunk, sizeof(chunk));
    }
    CHECK(r, out.size == 100000 && out.capacity >= out.size);
    for (int i = 0; i < 1000; i++) {
        correct = correct && out.data[i * 100] == 'a' + i % 26 && out.data[i * 100 + 99] == '#';
    }
    CHECK(r, correct);
    output_free(&out);
}

static void test_failure(t_report *r) {
    t_output out;

    output_init(&out);
    output_append_str(&out, "debut");
    CHECK(r, output_append(&out, "x", SIZE_MAX) == -1);
    CHECK(r, out.failed == 1 && contains(&out, "debut"));
    CHECK(r, output_append_str(&out, "suite") == -1);
    CHECK(r, contains(&out, "debut"));
    output_free(&out);
    CHECK(r, out.failed == 0);
}

static void test_format(t_report *r) {
    t_output out;
    char long_text[3001];

    output_init(&out);
    CHECK(r, output_appendf(&out, "\x1b[%zu;%zuH", (size_t)3, (size_t)7) == 0);
    CHECK(r, contains(&out, "\x1b[3;7H"));
    CHECK(r, output_appendf(&out, "%s|%d", "fin", -42) == 0);
    CHECK(r, contains(&out, "\x1b[3;7Hfin|-42"));
    output_free(&out);
    memset(long_text, 'x', sizeof(long_text) - 1);
    long_text[sizeof(long_text) - 1] = '\0';
    CHECK(r, output_appendf(&out, "<%s>", long_text) == 0);
    CHECK(r, out.size == 3002 && out.data[0] == '<' && out.data[3000] == 'x' && out.data[3001] == '>');
    output_free(&out);
}

static void test_format_after_failure(t_report *r) {
    t_output out;

    output_init(&out);
    output_append_str(&out, "a");
    output_append(&out, "x", SIZE_MAX);
    CHECK(r, output_appendf(&out, "%d", 1) == -1 && contains(&out, "a"));
    output_free(&out);
}

void test_output(t_report *report) {
    test_append(report);
    test_growth(report);
    test_failure(report);
    test_format(report);
    test_format_after_failure(report);
}
