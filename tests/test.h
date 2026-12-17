#ifndef TEST_H
#define TEST_H

typedef struct s_report {
    int passed;
    int failed;
} t_report;

#define STRINGIFY(x) #x
#define TO_STRING(x) STRINGIFY(x)
#define LOCATION __FILE__ ":" TO_STRING(__LINE__)
#define CHECK(report, condition) check(report, condition, LOCATION, #condition)

void check(t_report *report, int condition, const char *location, const char *text);
void test_decode(t_report *report);
void test_output(t_report *report);
void test_draw(t_report *report);
void test_lines(t_report *report);
void test_file(t_report *report);
void test_cursor(t_report *report);
void test_update(t_report *report);

#endif
