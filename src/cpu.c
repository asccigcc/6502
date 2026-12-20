#include <stdio.h>
#include "cpu.h"

void cpu_info(void)
{
  printf("6502: 8-bit data, 16-bit address bus (%d KB)\n", (1 << 16) / 1024);
}
