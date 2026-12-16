CC       ?= gcc
CFLAGS   ?= -std=c11 -Wall -Wextra -pedantic -O2
CPPFLAGS ?= -Isrc
LDFLAGS  ?=
LDLIBS   ?=

CFLAGS += -MMD -MP

SRC    := $(wildcard src/*.c)
OBJ    := $(SRC:src/%.c=build/%.o)
DEPS   := $(OBJ:.o=.d)
TARGET := bin/bignum

.PHONY: all clean run test

all: $(TARGET)

$(TARGET): $(OBJ) | bin
	$(CC) $(LDFLAGS) -o $@ $(OBJ) $(LDLIBS)

build/%.o: src/%.c | build
	$(CC) $(CPPFLAGS) $(CFLAGS) -c $< -o $@

bin build:
	mkdir -p $@

run: $(TARGET)
	./$(TARGET)

test: $(TARGET)
	./tests/run-tests.sh

clean:
	rm -rf build bin out.txt

-include $(DEPS)
