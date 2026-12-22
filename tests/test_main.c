#include "test.h"

int tests_run = 0;
int tests_failed = 0;

void test_read16_is_little_endian(void);
void test_write_then_read_returns_value(void);
void test_address_wraps_at_ffff(void);

int main(void)
{
  RUN_TEST(test_read16_is_little_endian);
  RUN_TEST(test_write_then_read_returns_value);
  RUN_TEST(test_address_wraps_at_ffff);

  printf("\n%d tests, %d failed\n", tests_run, tests_failed);
  return tests_failed == 0 ? 0 : 1;
}
