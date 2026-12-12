# 10. Raw storage, typed data and trade-offs

Run `make && ./build/typed-arena` and open
[typed-arena.c](../examples/typed-arena.c). Two `Sample` records should
have a total weight of 7.75; compare their requested bytes with the
capacity in the dump.

An allocator accepts sizes, not type descriptors: the caller asks for
enough properly aligned bytes and receives a `void *`. The pointer
converts to `Sample *` without an explicit cast, and the two stores
initialize that raw storage as records. `sizeof *readings` tracks the
element type if it changes. For a variable element count, check the size
multiplication first (see [`arena_calloc`](../src/arena.c)); zeroed bytes
alone do not construct an arbitrary C value.

The application can free individual blocks or destroy a whole arena to
release all of its storage at once. Destroying the arena invalidates all
of its allocations even if pointers still exist. A Ruby or Java collection
holding references would normally keep those objects alive instead.

**Try it:** Free the readings before destroying the arena and dump it
again. Predict the final number of free blocks. Then trace a resize in
`make demo`: how does `arena_realloc` make space without copying when it
can? In [test_arena.c](../tests/test_arena.c) find the case where another
live block forces copying. The trade-off here is simplicity: a fixed
memory budget and linear list searches, rather than a production heap's
concurrency and growth machinery.
