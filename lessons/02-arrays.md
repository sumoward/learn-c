# 2. Arrays are not pointers

Run `make && ./build/arrays` and open [arrays.c](../examples/arrays.c).
The two lookups print 8 and the sum is 30. Those numbers stay the same even
if the machine prints different byte sizes.

An array holds its elements contiguously. In most expressions `values`
converts to a pointer to its first element. `sizeof values` is an exception:
it measures the whole array, and the compiler can divide by the size of one
element to get the length. After conversion, `sizeof first` measures only
the pointer. A parameter spelled `const int values[]` would still be adjusted
to a pointer; it would not recover the length.

`values[2]` means `*(values + 2)`. The increment is scaled by
`sizeof(int)`, not one byte. Unlike a Python list (or Java array), a C
pointer carries neither a length nor automatic bounds checks.

**Try it:** Add 32 to the initializer and verify that the length and sum
change without changing `sum`. Pass `length - 1` and predict which element
is skipped. Keep that explicit length in mind when reading
[`arena_calloc`](../src/arena.c), which converts a count and element size
into a byte request.
