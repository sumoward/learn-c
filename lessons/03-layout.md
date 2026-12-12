# 3. Struct layout, alignment and padding

Run `make && ./build/layout` and open [layout.c](../examples/layout.c).
Compare the printed offsets with the member sizes. Why might `value` begin
more than one byte after `kind`?

A struct stores its members in order, but the compiler may insert padding
before a member to satisfy its alignment and at the end so every element of
a struct array can start at the correct boundary. `sizeof` includes that
padding; `offsetof` locates a specific member. The exact layout depends on
the target ABI, so don't treat a struct's bytes as a portable file format.

A JavaScript object does not let you choose an in-memory record layout by
declaring its properties. C struct layout is something you can measure and
design around. In [arena.c](../src/arena.c), the `Block` header consumes
`HEADER_SIZE` bytes, which rounds `sizeof(Block)` up to
`_Alignof(max_align_t)` so the payload is suitable for fundamentally aligned
types.

**Try it:** Move `flags` to immediately after `kind` and rerun. Which offsets
and sizes changed? Compare your measured alignment with the alignment shown
by `make demo`.
