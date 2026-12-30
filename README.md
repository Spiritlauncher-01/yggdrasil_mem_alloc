# Yggdrasil

A small educational memory allocator written in C, built to explore how dynamic memory allocation works under the hood on Linux.

## About

Yggdrasil is a learning project that implements basic memory allocation functionality using Linux virtual memory management.

Instead of relying directly on the standard C allocation functions, it uses `mmap()` and `munmap()` to manage memory.

The goal is to understand memory allocation, pointer arithmetic, memory alignment, and allocation management by implementing the fundamentals from scratch.

## Features

- [x] Memory allocation with `yggs_malloc()`
- [x] Memory deallocation with `yggs_free()`
- [x] Zero-initialized allocation with `yggs_calloc()`
- [x] Memory resizing with `yggs_realloc()`
- [x] Allocation metadata
- [x] Basic memory alignment support
- [x] Comprehensive test coverage

## Project Structure

```text
yggdrasil/
├── include/
│   └── yggdrasil.h
├── src/
│   └── memory.c
├── tests/
│   ├── alignment.c
│   ├── test_memory.c
│   └── test_allocations.c
├── apps/
│   └── notes.c
├── Makefile
├── README.md
└── .gitignore
```

## Building

Requirements:

- Linux
- GCC or Clang
- GNU Make

Build the project:

```bash
make
```

Run tests:

```bash
make test
```

Clean compiled binaries:

```bash
make clean
```

## Usage

Include the Yggdrasil header:

```c
#include "yggdrasil.h"
```

Example:

```c
#include <stdio.h>
#include "yggdrasil.h"

int main(void)
{
    int *number = yggs_malloc(sizeof(int));

    if (number == NULL)
        return 1;

    *number = 42;

    printf("%d\n", *number);

    yggs_free(number);

    return 0;
}
```

## Learning Goals

This project explores:

- Linux virtual memory management
- `mmap()` and `munmap()`
- Allocation metadata and memory layout
- Pointer arithmetic
- Memory alignment
- Integer overflow protection
- Memory allocation and deallocation
- Testing low-level C code

## Status

Yggdrasil is an educational project under development. It is not intended to replace production memory allocators or the standard C library allocator.

## License

MIT License (planned).
