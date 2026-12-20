#ifndef CPU_H
#define CPU_H

#include <stdint.h>

typedef struct {
  uint8_t a; // accumulator (arithmetic and logic)
  uint8_t x; // Index (Counters and offsets for addressing memory)
  uint8_t y;
  uint8_t sp; // Stack pointer (Point into the stack)
  uint16_t pc; // Program counter (Address of the next instruction byte)
  uint8_t p; // Status (Seven flags, one per bit)
} CPU;

enum {
  FLAG_C = 1 << 0,
  FLAG_Z = 1 << 1,
  FLAG_I = 1 << 2,
  FLAG_D = 1 << 3,
  FLAG_B = 1 << 4,
  FLAG_U = 1 << 5,
  FLAG_V = 1 << 6,
  FLAG_N = 1 << 7
};

void cpu_info(void);
void cpu_reset(CPU *cpu);


#endif
