#include <stdint.h>

uint8_t bus_read(uint16_t addr);
void bus_write(uint16_t addr, uint8_t value);
uint16_t read16(uint16_t addr);
