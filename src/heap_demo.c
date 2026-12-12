#include "arena.h"

#include <stdio.h>
#include <stdlib.h>

static int run(Arena *arena)
{
    puts("1. Fresh heap");
    arena_dump(arena, stdout);

    unsigned char *a = arena_malloc(arena, 96);
    unsigned char *b = arena_malloc(arena, 192);
    unsigned char *c = arena_calloc(arena, 8, sizeof *c);
    if (a == NULL || b == NULL || c == NULL) {
        return EXIT_FAILURE;
    }
    a[0] = 42;
    printf("\n2. Three allocations split the free space (C[0] = %u)\n",
           (unsigned)c[0]);
    arena_dump(arena, stdout);

    arena_free(arena, b);
    puts("\n3. Free B: the live C keeps the two holes apart");
    arena_dump(arena, stdout);

    unsigned char *grown = arena_realloc(arena, a, 160);
    if (grown == NULL) {
        return EXIT_FAILURE;
    }
    printf("\n4. Grow A into the hole on its right; A[0] is still %u\n",
           (unsigned)grown[0]);
    arena_dump(arena, stdout);

    arena_free(arena, grown);
    arena_free(arena, c);
    puts("\n5. Free everything: neighboring free blocks merge");
    arena_dump(arena, stdout);
    return EXIT_SUCCESS;
}

int main(void)
{
    Arena *arena = arena_create(1024);
    if (arena == NULL) {
        fputs("Could not create demo arena\n", stderr);
        return EXIT_FAILURE;
    }

    int status = run(arena);
    if (status != EXIT_SUCCESS) {
        fputs("Could not allocate demo blocks\n", stderr);
    }
    arena_destroy(arena);
    return status;
}
