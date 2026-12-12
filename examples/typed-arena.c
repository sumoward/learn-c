#include "arena.h"

#include <stdio.h>
#include <stdlib.h>

typedef struct {
    int id;
    double weight;
} Sample;

int main(void)
{
    Arena *arena = arena_create(512);
    if (arena == NULL) {
        return EXIT_FAILURE;
    }

    Sample *readings = arena_malloc(arena, 2 * sizeof *readings);
    if (readings == NULL) {
        arena_destroy(arena);
        return EXIT_FAILURE;
    }
    readings[0] = (Sample){.id = 1, .weight = 3.5};
    readings[1] = (Sample){.id = 2, .weight = 4.25};
    printf("IDs %d and %d: total weight = %.2f\n",
           readings[0].id, readings[1].id, readings[0].weight + readings[1].weight);
    arena_dump(arena, stdout);

    arena_destroy(arena);
    return EXIT_SUCCESS;
}
