# 1. Values, addresses and pointers

Run `make && ./build/pointers` and open [pointers.c](../examples/pointers.c).
Both printed values should be 42; the address can change on every run.

`int count = 41` makes an object that stores an integer. `&count` gives its
address, `int *alias` stores that address, and `*alias` names the integer
there. C passes every argument by value: `increment` gets a copy of the
pointer, but both pointers name the same object. `++*value` increments that
object, not the pointer. Pass `(void *)alias` to `printf`'s `%p`.

A Java reference similarly lets two callers see the same mutable object, but
Java won't give you the address of a local `int`. In C the type of the pointed-to
object matters: dereferencing a pointer requires a live object of the right type.

**Try it:** Change `increment` to take an `int` rather than `int *`, increment
and print that parameter, and call it as `increment(count)`. Why is the
caller's `count` still 41? Now trace the pointer returned by
[`arena_malloc`](../src/arena.c): it points inside the arena, not to a
separate copy of those bytes.
