# Сборка всех программ репозитория.
#   make          - собрать всё в папку build/
#   make test     - собрать и прогнать автотесты
#   make clean    - удалить build/
#   make run P=07-strings/letter-frequency   - собрать и запустить одну программу

CC      ?= gcc
CFLAGS  ?= -std=c11 -Wall -Wextra -pedantic -O2
LDLIBS  := -lm

SRC := $(wildcard 0*/*.c)
BIN := $(patsubst %.c,build/%,$(SRC))

.PHONY: all test clean run

all: $(BIN)

build/%: %.c
	@mkdir -p $(dir $@)
	$(CC) $(CFLAGS) $< -o $@ $(LDLIBS)

test: all
	@bash tests/run-tests.sh

run: build/$(P)
	@./build/$(P)

clean:
	rm -rf build
