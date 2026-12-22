CC = clang
CFLAGS = -std=c17 -Wall -Wextra -Wpedantic -g -O0
LDFLAGS = -fsanitize=address,undefined

SRC = $(wildcard src/*.c)
OBJ = $(patsubst src/%.c,build/%.o,$(SRC))
TARGET = build/emu

LLVM = /opt/homebrew/opt/llvm/bin
COVFLAGS = -fprofile-instr-generate -fcoverage-mapping

LIB_SRC = $(filter-out src/main.c,$(SRC))
TEST_SRC = $(wildcard tests/*.c)
TEST_BIN = build/tests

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

$(TEST_BIN): $(LIB_SRC) $(TEST_SRC) $(wildcard src/*.h tests/*.h)
				@mkdir -p $(dir $@)
				$(CC) $(CFLAGS) $(COVFLAGS) -Isrc -o $@ $(LIB_SRC) $(TEST_SRC) $(LDFLAGS) $(COVFLAGS)

test: $(TEST_BIN)
				./$(TEST_BIN)

coverage: $(TEST_BIN)
				LLVM_PROFILE_FILE=build/tests.profraw ./$(TEST_BIN)
				$(LLVM)/llvm-profdata merge -sparse build/tests.profraw -o build/tests.profdata
				$(LLVM)/llvm-cov report $(TEST_BIN) -instr-profile=build/tests.profdata $(LIB_SRC)
				$(LLVM)/llvm-cov show   $(TEST_BIN) -instr-profile=build/tests.profdata $(LIB_SRC) \
					-format=html -output-dir=build/coverage
				@echo "open build/coverage/index.html"

.PHONY: run clean test coverage

