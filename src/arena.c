#include "arena.h"

#include <stdint.h>
#include <stdlib.h>
#include <string.h>

typedef struct Block {
    size_t capacity;
    size_t requested; /* Zero denotes a free block. */
    struct Block *next_free;
} Block;

struct Arena {
    unsigned char *base;
    size_t bytes;
    Block *free_head;
};

#define ALIGNMENT ((size_t)_Alignof(max_align_t))
#define HEADER_SIZE (sizeof(Block) + (ALIGNMENT - sizeof(Block) % ALIGNMENT) % ALIGNMENT)

static size_t block_offset(const Arena *arena, const Block *block)
{
    return (size_t)((const unsigned char *)block - arena->base);
}

static Block *block_at(const Arena *arena, size_t offset)
{
    return (Block *)(arena->base + offset);
}

static size_t payload_offset(const Arena *arena, const Block *block)
{
    return block_offset(arena, block) + HEADER_SIZE;
}

static size_t block_end(const Arena *arena, const Block *block)
{
    return payload_offset(arena, block) + block->capacity;
}

static Block *header_for(const Arena *arena, const void *ptr)
{
    size_t offset = (size_t)((const unsigned char *)ptr - arena->base);
    return block_at(arena, offset - HEADER_SIZE);
}

static size_t aligned_size(size_t bytes)
{
    size_t padding = (ALIGNMENT - bytes % ALIGNMENT) % ALIGNMENT;
    return bytes <= SIZE_MAX - padding ? bytes + padding : 0;
}

Arena *arena_create(size_t bytes)
{
    bytes -= bytes % ALIGNMENT;
    if (bytes < HEADER_SIZE + ALIGNMENT || bytes > PTRDIFF_MAX) {
        return NULL;
    }

    Arena *arena = malloc(sizeof *arena);
    if (arena == NULL) {
        return NULL;
    }
    arena->base = malloc(bytes);
    if (arena->base == NULL) {
        free(arena);
        return NULL;
    }

    arena->bytes = bytes;
    arena->free_head = block_at(arena, 0);
    *arena->free_head = (Block){.capacity = bytes - HEADER_SIZE};
    return arena;
}

void arena_destroy(Arena *arena)
{
    if (arena != NULL) {
        free(arena->base);
        free(arena);
    }
}

static Block *split_tail(const Arena *arena, Block *block, size_t needed)
{
    size_t leftover = block->capacity - needed;
    if (leftover < HEADER_SIZE + ALIGNMENT) {
        return NULL;
    }

    Block *tail = block_at(arena, payload_offset(arena, block) + needed);
    *tail = (Block){.capacity = leftover - HEADER_SIZE};
    block->capacity = needed;
    return tail;
}

static void join_right(Block *left, const Block *right)
{
    left->capacity += HEADER_SIZE + right->capacity;
    left->next_free = right->next_free;
}

static void insert_free(Arena *arena, Block *block)
{
    Block *prev = NULL;
    Block **link = &arena->free_head;
    size_t offset = block_offset(arena, block);
    while (*link != NULL && block_offset(arena, *link) < offset) {
        prev = *link;
        link = &prev->next_free;
    }

    block->next_free = *link;
    *link = block;
    Block *right = block->next_free;
    if (right != NULL && block_end(arena, block) == block_offset(arena, right)) {
        join_right(block, right);
    }
    if (prev != NULL && block_end(arena, prev) == offset) {
        join_right(prev, block);
    }
}

void *arena_malloc(Arena *arena, size_t bytes)
{
    size_t needed = aligned_size(bytes);
    if (needed == 0) {
        return NULL;
    }

    Block **link = &arena->free_head;
    while (*link != NULL && (*link)->capacity < needed) {
        link = &(*link)->next_free;
    }
    Block *block = *link;
    if (block == NULL) {
        return NULL;
    }

    Block *tail = split_tail(arena, block, needed);
    if (tail != NULL) {
        tail->next_free = block->next_free;
        *link = tail;
    } else {
        *link = block->next_free;
    }
    block->next_free = NULL;
    block->requested = bytes;
    return arena->base + payload_offset(arena, block);
}

void *arena_calloc(Arena *arena, size_t count, size_t size)
{
    if (size != 0 && count > SIZE_MAX / size) {
        return NULL;
    }

    size_t bytes = count * size;
    void *ptr = arena_malloc(arena, bytes);
    if (ptr != NULL) {
        memset(ptr, 0, bytes);
    }
    return ptr;
}

void arena_free(Arena *arena, void *ptr)
{
    if (ptr != NULL) {
        Block *block = header_for(arena, ptr);
        block->requested = 0;
        insert_free(arena, block);
    }
}

static int consume_free_right(Arena *arena, Block *block, size_t needed)
{
    size_t end = block_end(arena, block);
    if (end == arena->bytes) {
        return 0;
    }
    Block *right = block_at(arena, end);
    if (right->requested != 0 ||
        block->capacity + HEADER_SIZE + right->capacity < needed) {
        return 0;
    }

    Block **link = &arena->free_head;
    while (*link != right) {
        link = &(*link)->next_free;
    }
    *link = right->next_free;
    block->capacity += HEADER_SIZE + right->capacity;
    return 1;
}

void *arena_realloc(Arena *arena, void *ptr, size_t bytes)
{
    if (ptr == NULL) {
        return arena_malloc(arena, bytes);
    }
    if (bytes == 0) {
        arena_free(arena, ptr);
        return NULL;
    }
    size_t needed = aligned_size(bytes);
    if (needed == 0) {
        return NULL;
    }

    Block *block = header_for(arena, ptr);
    if (needed <= block->capacity || consume_free_right(arena, block, needed)) {
        Block *tail = split_tail(arena, block, needed);
        if (tail != NULL) {
            insert_free(arena, tail);
        }
        block->requested = bytes;
        return ptr;
    }

    void *replacement = arena_malloc(arena, bytes);
    if (replacement != NULL) {
        memcpy(replacement, ptr, block->requested);
        arena_free(arena, ptr);
    }
    return replacement;
}

ArenaStats arena_stats(const Arena *arena)
{
    ArenaStats stats = {0};
    for (size_t offset = 0; offset < arena->bytes;) {
        const Block *block = block_at(arena, offset);
        stats.blocks++;
        stats.requested_bytes += block->requested;
        if (block->requested == 0) {
            stats.free_blocks++;
            stats.free_bytes += block->capacity;
            if (block->capacity > stats.largest_free) {
                stats.largest_free = block->capacity;
            }
        }
        offset = block_end(arena, block);
    }
    return stats;
}

void arena_dump(const Arena *arena, FILE *out)
{
    fprintf(out, "Arena: %zu bytes | header: %zu | alignment: %zu\n",
            arena->bytes, HEADER_SIZE, ALIGNMENT);
    fprintf(out, " header  payload  capacity  requested  state\n");
    for (size_t offset = 0; offset < arena->bytes;) {
        const Block *block = block_at(arena, offset);
        fprintf(out, "%7zu  %7zu  %8zu  %9zu  %s\n", offset,
                payload_offset(arena, block), block->capacity, block->requested,
                block->requested == 0 ? "free" : "live");
        offset = block_end(arena, block);
    }

    ArenaStats stats = arena_stats(arena);
    fprintf(out, "Free payload: %zu bytes in %zu block(s); largest hole: %zu\n",
            stats.free_bytes, stats.free_blocks, stats.largest_free);
}
