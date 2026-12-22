#ifndef BUS_H
#define BUS_H

#include <stdint.h>

uint8_t bus_read(uint16_t addr);
void bus_write(uint16_t addr, uint8_t value);
void bus_clear(void);
uint16_t read16(uint16_t addr);

#endif
