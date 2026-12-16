#include <errno.h>
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <unistd.h>
#include "test.h"
#include "file.h"

static int write_temp(char *path, const char *text, size_t size) {
    int fd = mkstemp(path);
    if (fd == -1) {
        return -1;
    }
    ssize_t written = write(fd, text, size);
    close(fd);
    return written == (ssize_t)size ? 0 : -1;
}

static void test_load_text(t_report *r) {
    char path[] = "/tmp/plume_test_XXXXXX";
    const char text[] = "#include <stdio.h>\r\n\nint main(void) {\n}";
    t_lines lines;

    lines_init(&lines);
    CHECK(r, write_temp(path, text, sizeof(text) - 1) == 0);
    CHECK(r, file_load(path, &lines) == 0);
    CHECK(r, lines.count == 4);
    CHECK(r, lines.count == 4 && strcmp(lines.items[0].chars, "#include <stdio.h>") == 0);
    CHECK(r, lines.count == 4 && lines.items[1].length == 0);
    CHECK(r, lines.count == 4 && strcmp(lines.items[3].chars, "}") == 0);
    lines_free(&lines);
    unlink(path);
}

static void test_load_big(t_report *r) {
    char path[] = "/tmp/plume_test_XXXXXX";
    size_t size = 100000;
    char *text = malloc(size);
    t_lines lines;
    int correct = text != NULL;

    lines_init(&lines);
    for (size_t i = 0; correct && i < size; i++) {
        text[i] = i % 100 == 99 ? '\n' : (char)('a' + i / 100 % 26);
    }
    CHECK(r, correct && write_temp(path, text, size) == 0);
    CHECK(r, file_load(path, &lines) == 0 && lines.count == 1000);
    for (size_t i = 0; correct && i < lines.count; i++) {
        correct = lines.items[i].length == 99 && lines.items[i].chars[0] == (char)('a' + i % 26);
    }
    CHECK(r, correct);
    lines_free(&lines);
    free(text);
    unlink(path);
}

static void test_load_errors(t_report *r) {
    char path[] = "/tmp/plume_test_XXXXXX";
    t_lines lines;

    lines_init(&lines);
    CHECK(r, write_temp(path, "", 0) == 0);
    CHECK(r, file_load(path, &lines) == 0 && lines.count == 0);
    unlink(path);
    CHECK(r, file_load(path, &lines) == -1 && errno == ENOENT);
    CHECK(r, file_load("/tmp", &lines) == -1);
    CHECK(r, lines.count == 0);
    lines_free(&lines);
}

void test_file(t_report *report) {
    test_load_text(report);
    test_load_big(report);
    test_load_errors(report);
}
