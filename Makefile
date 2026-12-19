CC = clang
CFLAGS = -std=c17 -Wall -Wextra -Wpedantic -g -O0
LDFLAGS = -fsanitize=address,undefined

SRC = $(wildcard src/*.c)
OBJ = $(patsubst src/%.c,build/%.o,$(SRC))
TARGET = build/emu

$(TARGET): $(OBJ)
				$(CC) $(LDFLAGS) -o $@ $^

build/%.o: src/%.c
				mkdir -p $(dir $@)
				$(CC) $(CFLAGS) -MMD -MP -c -o $@ $<

-include $(OBJ:.o=.d)

run: $(TARGET)
				./$(TARGET)

clean:
				rm -rf build

.PHONY: run clean

