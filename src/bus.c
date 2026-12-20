#include <stdint.h>
#include "bus.h"

// Lets keep private the memory bus
static uint8_t memory[65536];

uint8_t bus_read(uint16_t addr)
{
  return memory[addr];
}

void bus_write(uint16_t addr, uint8_t value)
{
  memory[addr] = value;
}

uint16_t read16(uint16_t addr)
{
  uint8_t low = bus_read(addr);
  uint8_t high = bus_read(addr+1);

  return (uint16_t)(low | (high << 8));
}
