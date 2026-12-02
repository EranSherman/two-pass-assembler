CC = gcc
CPPFLAGS = -Iinclude
CFLAGS = -ansi -Wall -Wextra -pedantic -g
TARGET = assembler
SOURCES = $(wildcard src/*.c)
OBJECTS = $(patsubst src/%.c,build/%.o,$(SOURCES))
DEPS = $(OBJECTS:.o=.d)

.PHONY: all test clean
all: $(TARGET)

$(TARGET): $(OBJECTS)
	$(CC) $(CFLAGS) $(LDFLAGS) -o $@ $^ $(LDLIBS)

build/%.o: src/%.c
	@mkdir -p build
	$(CC) $(CPPFLAGS) $(CFLAGS) -MMD -MP -c $< -o $@

-include $(DEPS)

test: $(TARGET)
	python3 tests/run_tests.py

clean:
	rm -rf build $(TARGET)
