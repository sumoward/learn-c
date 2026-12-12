#include "arena.h"

#include <stdio.h>
#include <stdlib.h>

int main(void)
{
    Arena *arena = arena_create(256);
    if (arena == NULL) {
        return EXIT_FAILURE;
    }
    printf("The linked allocator reports %zu free block(s).\n",
           arena_stats(arena).free_blocks);
    arena_destroy(arena);
    return EXIT_SUCCESS;
}
