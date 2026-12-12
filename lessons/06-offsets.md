# 6. Byte offsets and casts

Run `make && ./build/offsets` and open [offsets.c](../examples/offsets.c).
The printed offset is 3 and the text starts there.

C pointer arithmetic advances in elements and is only defined within the
same array object or to the position just past the end. You can't
dereference that one-past pointer. Subtracting pointers within the same
array gives an element distance of type `ptrdiff_t`. When the pointer is
`unsigned char *`, each step is one C byte, making it useful for working
with raw storage. C11 doesn't define arithmetic on `void *`.

Casting a pointer changes how you access the storage, not the underlying
bytes. Here `memcpy` copies the text and its null terminator into the
buffer, and the cast lets `printf` read it as a string. In
[`block_at` and `header_for`](../src/arena.c), the allocator first calculates
a byte position, then uses a `Block *` to access the aligned header it
created at that position. A cast cannot fix a misaligned address.

**Try it:** Set the offset to 4; all four bytes of `"C11"` still fit. Why
would an offset of 5 be invalid for that copy? Contrast that calculation
with JavaScript's `DataView`, which receives its offsets in bytes and
checks the view's bounds.
