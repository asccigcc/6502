#include "test.h"
#include "../src/bus.h"
#include <stdint.h>

void test_read16_is_little_endian(void)
{
  // Arrange
  bus_clear();
  bus_write(0x1000, 0x34);
  bus_write(0x1001, 0x12);

  // Act
  uint16_t value = read16(0x1000);

  // Assert
  TEST_ASSERT_EQUAL_HEX(0x1234, value);
}

void test_write_then_read_returns_value(void)
{
  bus_clear();
  bus_write(0x1000, 0x34);

  uint16_t value = bus_read(0x1000);

  TEST_ASSERT_EQUAL_HEX(0x34, value);
}

void test_address_wraps_at_ffff(void)
{
  bus_clear();
  bus_write(0x0000, 0x12);
  bus_write(0xFFFF, 0xEA);

  uint16_t value = read16(0xFFFF);

  TEST_ASSERT_EQUAL_HEX(0x12EA, value);
}
