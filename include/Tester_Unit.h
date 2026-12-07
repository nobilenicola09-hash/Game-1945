#ifndef TESTER_UNIT_H
#define TESTER_UNIT_H

#include <stdio.h>
#include <stdbool.h>

#define TESTER_INT_EQ(expect, actual) do { \
    int _exp = (expect); \
    int _act = (actual); \
    if (_exp != _act) { \
        printf("%s: expected %d but was %d [%s:%d]\n", \
               __func__, _exp, _act, __FILE__, __LINE__); \
    } \
} while (0)

#define TESTER_TRUE(actual) do { \
    if (!(actual)) { \
        printf("%s: expected true but was false [%s:%d]\n", \
               __func__, __FILE__, __LINE__); \
    } \
} while (0)

#define TESTER_CASE(name) static void name(void)

#define TESTER_RUNNER(...) \
int main(void) { \
    void (*tests[])(void) = { __VA_ARGS__ }; \
    int count = (int)(sizeof(tests) / sizeof(tests[0])); \
    for (int i = 0; i < count; ++i) { \
        tests[i](); \
    } \
    puts("TEST run completed!"); \
    return 0; \
}

#endif // TESTER_UNIT_H