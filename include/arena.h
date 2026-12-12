#ifndef LEARN_C_ARENA_H
#define LEARN_C_ARENA_H

#include <stddef.h>
#include <stdio.h>

typedef struct Arena Arena;

typedef struct {
    size_t blocks;
    size_t free_blocks;
    size_t requested_bytes;
    size_t free_bytes;
    size_t largest_free;
} ArenaStats;

/* bytes is the backing region size (including block headers), rounded down
   to a multiple of _Alignof(max_align_t). Returns NULL on failure. */
Arena *arena_create(size_t bytes);
void arena_destroy(Arena *arena);

/* The arena must be live. Non-NULL allocation pointers passed to free or
   realloc must be the start of a live allocation from that same arena.
   malloc/calloc of zero return NULL; realloc(p, 0) frees p and returns NULL.
   On nonzero realloc failure, p stays live and its contents are unchanged.
   Payloads support C11 fundamental alignment, not over-aligned types. */
void *arena_malloc(Arena *arena, size_t bytes);
void *arena_calloc(Arena *arena, size_t count, size_t size);
void arena_free(Arena *arena, void *ptr);
void *arena_realloc(Arena *arena, void *ptr, size_t bytes);

ArenaStats arena_stats(const Arena *arena);
void arena_dump(const Arena *arena, FILE *out);

#endif
