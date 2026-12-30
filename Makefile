
CC = gcc
CFLAGS = -Wall -Wextra -Wpedantic -Iinclude -std=c11

MEM_SRC = src/memory.c
MEM_TEST = tests/test_memory.c
APP_SRC = apps/notes.c
ALIGN_TEST = tests/alignment.c
ALLOC_TEST = tests/test_allocation.c





all: test_memory notes alignment

test_memory: $(MEM_SRC) $(MEM_TEST)
	$(CC) $(CFLAGS) $(MEM_SRC) $(MEM_TEST) -o test_memory

notes: $(MEM_SRC) $(APP_SRC)
	$(CC) $(CFLAGS) $(MEM_SRC) $(APP_SRC) -o notes

alignment: $(ALIGN_TEST)
	$(CC) $(CFLAGS) $(ALIGN_TEST) -o alignment

test_allocation: $(MEM_SRC) $(ALLOC_TEST)
	$(CC) $(CFLAGS) $(MEM_SRC) $(ALLOC_TEST) -o test_allocation

test-mem: test_memory
	./test_memory

test-app: notes
	./notes

test-alignment: alignment
	./alignment

test-alloc: test_allocation
	./test_allocation



test: test-mem test-app

clean:
	rm -f test_memory notes

.PHONY: all test test-mem test-app clean
