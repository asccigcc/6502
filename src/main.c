#include <stdio.h>
#include "cpu.h"
#include "bus.h"

int main(void)
{
  cpu_info();

  bus_write(0x1000, 0x34);
  bus_write(0x1001, 0x12);

  printf("byte at $1000 $%02X\n", bus_read(0x1000));
  printf("word at $1000 $%04X\n", read16(0x1000));

  return 0;
}
