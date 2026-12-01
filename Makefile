.PHONY: build test

build:
	cmake -B build && cmake --build build

compile_commands: build
	ln -s $(shell pwd)/build/compile_commands.json compile_commands.json

TEST_BIN = bin/test
TEST_SOURCES = tests/test.c src/compiler.c src/parser.c src/lexic/lexic.c src/lexic/token.c src/lexic/automaton.c src/lexic/double_buffer.c

test: $(TEST_BIN)
	./$(TEST_BIN)

$(TEST_BIN): $(TEST_SOURCES)
	mkdir -p bin
	gcc -std=c11 -Iinclude -Wall -o $(TEST_BIN) $(TEST_SOURCES)
