#ifndef TEST_H
#define TEST_H

#include <stdio.h>

extern int tests_run;
extern int tests_failed;

#define TEST_ASSERT_EQUAL_HEX(expected, actual)                                \
    do {                                                                       \
        unsigned long e_ = (unsigned long)(expected);                          \
        unsigned long a_ = (unsigned long)(actual);                            \
        if (e_ != a_) {                                                        \
            printf("   FAIL %s:%d: %s == %s, expected $%lX got $%lX\n",        \
                __FILE__, __LINE__, #actual, #expected, e_, a_);               \
            tests_failed++;                                                    \
            return;                                                            \
        }                                                                      \
    } while (0)
#define TEST_ASSERT_TRUE(cond)                                                 \
  do {                                                                         \
    if (!(cond)) {                                                             \
      printf("  FAIL %s:%d: %s\n", __FILE__, __LINE__, #cond);                 \
      tests_failed++;                                                          \
      return;                                                                  \
    }                                                                          \
  } while(0)

#define RUN_TEST(fn)                                                           \
  do {                                                                         \
    int failed_before = tests_failed;                                          \
    tests_run++;                                                               \
    fn();                                                                      \
    printf("%s %s\n", tests_failed == failed_before ? "ok" : "FAIL", #fn);     \
  } while (0)

#endif
