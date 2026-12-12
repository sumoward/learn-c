#include "arena.h"

#include <stdio.h>
#include <stdlib.h>

int main(void)
{
    Arena *arena = arena_create(512);
    if (arena == NULL) {
        return EXIT_FAILURE;
    }
    void *early = arena_malloc(arena, 48);
    void *guard = arena_malloc(arena, 48);
    if (early == NULL || guard == NULL) {
        arena_destroy(arena);
        return EXIT_FAILURE;
    }

    arena_free(arena, early);
    puts("Two holes separated by a live block:");
    arena_dump(arena, stdout);

    void *next = arena_malloc(arena, 32);
    if (next == NULL) {
        arena_destroy(arena);
        return EXIT_FAILURE;
    }
    puts("First fit places 32 bytes in the earlier hole:");
    arena_dump(arena, stdout);

    arena_free(arena, next);
    arena_free(arena, guard);
    puts("Releasing the guard lets the free blocks meet:");
    arena_dump(arena, stdout);
    arena_destroy(arena);
    return EXIT_SUCCESS;
}
