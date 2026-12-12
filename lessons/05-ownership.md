# 5. Ownership, cleanup and realloc

Run `make && ./build/ownership` and open
[ownership.c](../examples/ownership.c). Look for the suffix `ello` and the
final string `hello, C`.

`owner` is responsible for calling `free` once; `borrowed` is an interior
pointer into the same data. The names reflect a rule people enforce, not
something C checks for you. Dereferencing a dangling pointer, freeing an
interior pointer, and freeing an allocation twice are all invalid. Forget to
release the last owning pointer and you've leaked the allocation. A Java
or Python reference normally participates in keeping an object alive; a C
borrow doesn't.

For a nonzero size, a failed standard `realloc` leaves the original
allocation live. Store the result in a temporary or you may overwrite your
only pointer to it. If it succeeds, use only the returned pointer and
recompute any interior aliases. A C string also needs the trailing
null byte; `sizeof "hello, C"` counts it.

**Try it:** Make the suffix variable point to the new string after
`realloc`, and print through it. Then read the corresponding failure path
in [`arena_realloc`](../src/arena.c) and find where the old block is
released. The arena also defines exactly what its own zero-byte operations
do; don't assume those semantics about the standard library.
