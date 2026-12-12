# 9. Undefined behavior and sanitizers

Run `make demos` for the safe case in [bounds.c](../examples/bounds.c):
index 7 is the last byte of an eight-byte allocation. Run `make asan` to
exercise the normal project with AddressSanitizer (ASan) and
UndefinedBehaviorSanitizer (UBSan).

For a deliberately failing local example, run:

```sh
./build/asan/bounds --out-of-bounds
```

Index 8 is one byte past the allocation. The write has undefined behavior:
the C standard doesn't prescribe an exception, failure, or any other
result. Java would throw an array bounds exception and Python reports an
invalid list index. Expect the *instrumented* example to fail with a
`heap-buffer-overflow` report. Find the allocation and the write in its
stack traces. CI runs only the safe mode of this demo.

**Try it:** Change the safe mode's index to 6, rebuild with `make asan`,
and compare outputs. Unlike the example's system `malloc` call, arena
blocks live *inside* one system allocation. Without custom annotations,
ASan and Valgrind do not know the boundaries or lifetimes of individual
arena blocks. The randomized tests in [test_arena.c](../tests/test_arena.c)
check live contents to find some logical overlaps the tools might miss.
