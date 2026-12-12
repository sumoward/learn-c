# 8. Headers, object files and linking

Run `make && ./build/translation` and compare
[translation.c](../examples/translation.c), [arena.h](../include/arena.h),
and [arena.c](../src/arena.c). To see the separate steps from the repo
root, run:

```sh
cc -std=c11 -Iinclude -c examples/translation.c -o build/translation.o
cc -std=c11 -Iinclude -c src/arena.c -o build/lesson-arena.o
cc build/translation.o build/lesson-arena.o -o build/lesson-translation
./build/lesson-translation
```

The preprocessor inserts declarations from the header. The compiler turns
a source file and its included headers (a translation unit) into an object
file. The linker matches the function references in one object to the
definitions in the other. `typedef struct Arena Arena;` lets the caller use
an `Arena *` without knowing its layout.

A Python import loads a module at runtime. A C include is not a runtime
import and doesn't by itself provide function implementations.
The [Makefile](../Makefile) records which source files, headers and object
files must be ready before compiling or linking.

**Try it:** Omit `build/lesson-arena.o` from the link step. Why does
compiling the caller still work, even though linking it no longer works?
