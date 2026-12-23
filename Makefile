CC ?= cc
CFLAGS ?= -std=c11 -Wall -Wextra -Wpedantic -O2
PYTHON ?= python3
TARGET = build/text-search

.PHONY: all demo test sanitize clean

all: $(TARGET)

$(TARGET): src/text_search.c
	mkdir -p build
	$(CC) $(CFLAGS) $< -o $@

demo: $(TARGET)
	./$(TARGET) software data < examples/notes.txt

test: $(TARGET)
	$(PYTHON) tests/test_search.py ./$(TARGET)

sanitize:
	mkdir -p build
	$(CC) -std=c11 -Wall -Wextra -Wpedantic -g -O1 -fno-omit-frame-pointer -fsanitize=address,undefined src/text_search.c -o build/text-search-sanitize
	$(PYTHON) tests/test_search.py ./build/text-search-sanitize

clean:
	rm -rf build
