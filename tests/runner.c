#include <stdio.h>
#include "test.h"

void check(t_report *report, int condition, const char *location, const char *text) {
    if (condition) {
        report->passed++;
        return;
    }
    report->failed++;
    fprintf(stderr, "ÉCHEC %s : %s\n", location, text);
}

int main(void) {
    t_report report = {0, 0};
    test_decode(&report);
    test_output(&report);
    test_draw(&report);
    test_lines(&report);
    test_file(&report);
    test_cursor(&report);
    test_update(&report);

    printf("%d tests réussis, %d échoués\n", report.passed, report.failed);
    return report.failed != 0;
}
