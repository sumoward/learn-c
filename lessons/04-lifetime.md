# 4. Automatic storage and allocated storage

Run `make && ./build/lifetime` and open [lifetime.c](../examples/lifetime.c).
The counter still reaches 42 after `make_counter` has returned.

Local `copy` has automatic storage duration. Its lifetime ends when its
block exits; a compiler might keep it on a stack or in a register, or
optimize it away. The local pointer `counter` also goes away when the
function returns. The object allocated by `malloc` is different: it stays
alive until `free`. Returning a copy of its address is fine; returning
`&copy` and then using it is not.

In Ruby or Python, returning a reference is normally enough to keep a
heap object alive. C does not keep a count of the pointers to an allocation.
The caller of `make_counter` owns the allocation and checks for failure
before dereferencing it.

**Try it:** Call `make_counter` twice and increment only the first result.
Then free both on every path, including when the second call fails.
Compare [`arena_create` and `arena_destroy`](../src/arena.c): even the arena
itself consists of allocated objects with an explicit owner.
