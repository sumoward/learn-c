# Learn C: build a tiny heap

[![CI](https://github.com/sumoward/learn-c/actions/workflows/ci.yml/badge.svg)](https://github.com/sumoward/learn-c/actions/workflows/ci.yml) [![C](https://img.shields.io/badge/C-Makefile-555555.svg)](Makefile) [![License: MIT](https://img.shields.io/badge/License-MIT-yellow.svg)](LICENSE)

Day 2 of the language-a-day series. Take one region of memory, hand out
pieces of it, and watch the holes appear when you give pieces back. This
C11 project builds a small allocator and a terminal demo that shows where
every block starts, how much space it holds, and whether it's in use.

In JavaScript, Java, Python, and Ruby, the runtime manages object storage
for you. Here you manipulate addresses, choose a layout for metadata,
and decide when to take back a piece of memory. The allocation API is
small enough to follow from the caller's pointer down to the raw bytes.

## Clone and run

You'll need Make and a C compiler (GCC or Clang), but no third-party
libraries. On Ubuntu, install `build-essential`; on macOS, run
`xcode-select --install` if you don't already have command-line tools.

```sh
git clone https://github.com/sumoward/learn-c.git
cd learn-c
make
make demo
make test
```

In the demo, look at stage **3**: two free blocks can't merge because a
live block separates them. Stage **4** grows A into B's old space and
preserves `A[0] = 42`. Stage **5** restores one free block. The numbers
in the first two columns are offsets in bytes from the start of the
region, not process addresses.

## Learning path

Run `make` first, or run all ten safe examples with `make demos`.
Each lesson has code to trace, something to notice in the output, and
an experiment to try.

| Lesson | Try it |
| --- | --- |
| 1. [Values, addresses and pointers](lessons/01-pointers.md) | `./build/pointers` |
| 2. [Arrays are not pointers](lessons/02-arrays.md) | `./build/arrays` |
| 3. [Struct layout, alignment and padding](lessons/03-layout.md) | `./build/layout` |
| 4. [Automatic storage and allocated storage](lessons/04-lifetime.md) | `./build/lifetime` |
| 5. [Ownership, cleanup and realloc](lessons/05-ownership.md) | `./build/ownership` |
| 6. [Byte offsets and casts](lessons/06-offsets.md) | `./build/offsets` |
| 7. [From one region to a heap](lessons/07-free-list.md) | `./build/free-list` |
| 8. [Headers, object files and linking](lessons/08-build.md) | `./build/translation` |
| 9. [Undefined behavior and sanitizers](lessons/09-sanitizers.md) | `./build/bounds`, then `make asan` |
| 10. [Raw storage, typed data and trade-offs](lessons/10-typed-arena.md) | `./build/typed-arena` |

## How the heap works

[`arena.h`](include/arena.h) is the public interface;
[`arena.c`](src/arena.c) implements it, and
[`heap_demo.c`](src/heap_demo.c) drives the visualization.
`arena_create` reserves a fixed-size region using the system `malloc`;
the allocator doesn't call the system for each request. It splits that
region into adjacent blocks:

```text
base ──► [header][live payload][header][free payload][header][live payload]
                               ▲
                     head of the free list
```

- Headers track aligned capacity and requested size. A free header
  holds a link to the next free block in address order.
- `arena_malloc` takes the first hole that fits and splits off the
  remaining space when it is large enough for another block.
- `arena_free` puts the block back on the list and merges physically
  adjacent holes. `arena_calloc` checks multiplication for overflow
  and zeros the requested bytes.
- `arena_realloc` can shrink a block, grow into free space on its
  right, or allocate and copy. If a nonzero resize fails, the old
  block is unchanged.
- `arena_destroy` releases the whole region and invalidates all
  pointers into it.

This is a teaching allocator, not a system `malloc` replacement.
It is single-threaded, does not grow, and does not diagnose invalid
pointers or double frees. Pass only pointers returned by that live
arena and not already freed, or `NULL`, to free and realloc. In
particular, never pass an arena pointer to the system `free`.
Requests of zero return `NULL`; resizing a live block to zero frees it.

## Build checks

```sh
make test
make asan       # needs a compiler with AddressSanitizer and UBSan
make valgrind   # needs Valgrind; use Linux
```

The [tests](tests/test_arena.c) check alignment, allocation failure,
fragmentation, coalescing, and reallocation, then run 15,000 reproducible
randomized operations while checking the contents of every live block.
[CI](.github/workflows/ci.yml) builds and runs the tests and examples with
GCC and Clang on Linux and Clang on macOS. Separate Linux jobs run the
sanitizers and Valgrind. These tools see the backing allocation, not the
individual arena blocks, so they complement rather than replace the
allocator's tests.

## Documentation

- [Project wiki](https://github.com/sumoward/learn-c/wiki)
- [Contributing](CONTRIBUTING.md)
- [Security policy](SECURITY.md)
- [Code of Conduct](CODE_OF_CONDUCT.md)

## Licence

MIT — see [LICENSE](LICENSE).
