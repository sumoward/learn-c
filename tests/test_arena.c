#include "arena.h"

#include <stdint.h>
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#define CHECK(condition) do { \
    if (!(condition)) { \
        fprintf(stderr, "%s:%d: %s failed\n", __FILE__, __LINE__, #condition); \
        exit(EXIT_FAILURE); \
    } \
} while (0)

static Arena *make_arena(size_t bytes)
{
    Arena *arena = arena_create(bytes);
    CHECK(arena != NULL);
    return arena;
}

static void check_restored(const Arena *arena, size_t capacity)
{
    ArenaStats stats = arena_stats(arena);
    CHECK(stats.blocks == 1);
    CHECK(stats.free_blocks == 1);
    CHECK(stats.requested_bytes == 0);
    CHECK(stats.free_bytes == capacity);
    CHECK(stats.largest_free == capacity);
}

static void test_limits_and_alignment(void)
{
    CHECK(arena_create(0) == NULL);
    CHECK(arena_create(1) == NULL);
    CHECK(arena_create(SIZE_MAX) == NULL);
    arena_destroy(NULL);

    Arena *arena = make_arena(4097);
    size_t capacity = arena_stats(arena).free_bytes;
    CHECK(arena_malloc(arena, 0) == NULL);
    CHECK(arena_malloc(arena, SIZE_MAX) == NULL);
    CHECK(arena_malloc(arena, capacity + 1) == NULL);
    CHECK(arena_calloc(arena, SIZE_MAX, 2) == NULL);
    CHECK(arena_calloc(arena, 0, 10) == NULL);
    CHECK(arena_calloc(arena, 10, 0) == NULL);
    arena_free(arena, NULL);
    CHECK(arena_realloc(arena, NULL, 0) == NULL);
    check_restored(arena, capacity);

    void *all = arena_malloc(arena, capacity);
    CHECK(all != NULL);
    CHECK(arena_malloc(arena, 1) == NULL);
    ArenaStats full = arena_stats(arena);
    CHECK(full.blocks == 1 && full.free_blocks == 0 && full.largest_free == 0);
    CHECK(full.requested_bytes == capacity && full.free_bytes == 0);
    arena_free(arena, all);

    void *almost_all = arena_malloc(arena, capacity - _Alignof(max_align_t));
    CHECK(almost_all != NULL);
    CHECK(arena_stats(arena).blocks == 1);
    arena_free(arena, almost_all);

    void *pointers[32];
    for (size_t i = 0; i < 32; i++) {
        pointers[i] = arena_malloc(arena, i + 1);
        CHECK(pointers[i] != NULL);
        CHECK((uintptr_t)pointers[i] % _Alignof(max_align_t) == 0);
    }
    CHECK(arena_stats(arena).requested_bytes == 32 * 33 / 2);
    for (size_t i = 0; i < 32; i++) {
        arena_free(arena, pointers[i]);
    }
    check_restored(arena, capacity);
    arena_destroy(arena);
}

static void test_first_fit_and_coalescing(void)
{
    Arena *arena = make_arena(4096);
    size_t capacity = arena_stats(arena).free_bytes;
    void *a = arena_malloc(arena, 64);
    void *b = arena_malloc(arena, 64);
    void *c = arena_malloc(arena, 64);
    void *d = arena_malloc(arena, 64);
    CHECK(a && b && c && d);

    arena_free(arena, c);
    arena_free(arena, a);
    ArenaStats holes = arena_stats(arena);
    CHECK(holes.free_blocks == 3);
    CHECK(holes.free_bytes > holes.largest_free);
    CHECK(arena_malloc(arena, holes.largest_free + 1) == NULL);
    void *first = arena_malloc(arena, 64);
    CHECK(first == a);
    arena_free(arena, first);

    arena_free(arena, b);
    CHECK(arena_stats(arena).free_blocks == 2);
    CHECK(arena_stats(arena).blocks == 3);
    arena_free(arena, d);
    check_restored(arena, capacity);
    arena_destroy(arena);
}

static void check_bytes(const unsigned char *ptr, size_t size, unsigned char byte)
{
    for (size_t i = 0; i < size; i++) {
        CHECK(ptr[i] == byte);
    }
}

static void test_calloc_and_realloc(void)
{
    Arena *arena = make_arena(4096);
    size_t capacity = arena_stats(arena).free_bytes;
    unsigned char *p = arena_realloc(arena, NULL, 200);
    CHECK(p != NULL);
    memset(p, 0xa5, 200);
    arena_free(arena, p);
    p = arena_calloc(arena, 25, 8);
    CHECK(p != NULL);
    check_bytes(p, 200, 0);

    memset(p, 0x5a, 200);
    unsigned char *smaller = arena_realloc(arena, p, 48);
    CHECK(smaller == p);
    check_bytes(smaller, 48, 0x5a);
    CHECK(arena_stats(arena).free_blocks == 1);
    CHECK(arena_stats(arena).blocks == 2);

    unsigned char *grown = arena_realloc(arena, smaller, 256);
    CHECK(grown == smaller);
    check_bytes(grown, 48, 0x5a);

    void *guard = arena_malloc(arena, 48);
    CHECK(guard != NULL);
    unsigned char *moved = arena_realloc(arena, grown, 512);
    CHECK(moved != NULL && moved != grown);
    check_bytes(moved, 48, 0x5a);

    memset(moved, 0xc3, 512);
    CHECK(arena_realloc(arena, moved, SIZE_MAX) == NULL);
    CHECK(arena_realloc(arena, moved, capacity) == NULL);
    check_bytes(moved, 512, 0xc3);
    CHECK(arena_realloc(arena, moved, 0) == NULL);
    arena_free(arena, guard);
    check_restored(arena, capacity);
    arena_destroy(arena);
}

typedef struct {
    unsigned char *ptr;
    size_t size;
    unsigned char byte;
} Slot;

static uint32_t random_word(uint32_t *seed)
{
    *seed ^= *seed << 13;
    *seed ^= *seed >> 17;
    *seed ^= *seed << 5;
    return *seed;
}

static void stress(uint32_t seed)
{
    Arena *arena = make_arena(8192);
    size_t capacity = arena_stats(arena).free_bytes;
    Slot slots[48] = {{0}};

    for (size_t step = 0; step < 5000; step++) {
        Slot *slot = &slots[random_word(&seed) % 48];
        size_t bytes = 1 + random_word(&seed) % 512;
        if (slot->ptr == NULL) {
            slot->ptr = arena_malloc(arena, bytes);
            if (slot->ptr != NULL) {
                slot->size = bytes;
                slot->byte = (unsigned char)(1 + random_word(&seed) % 255);
                memset(slot->ptr, slot->byte, bytes);
            }
        } else if (random_word(&seed) % 3 == 0) {
            arena_free(arena, slot->ptr);
            *slot = (Slot){0};
        } else {
            unsigned char *next = arena_realloc(arena, slot->ptr, bytes);
            if (next != NULL) {
                check_bytes(next, bytes < slot->size ? bytes : slot->size, slot->byte);
                slot->ptr = next;
                slot->size = bytes;
                memset(slot->ptr, slot->byte, bytes);
            }
        }

        size_t live_bytes = 0;
        for (size_t i = 0; i < 48; i++) {
            if (slots[i].ptr != NULL) {
                check_bytes(slots[i].ptr, slots[i].size, slots[i].byte);
                live_bytes += slots[i].size;
            }
        }
        CHECK(arena_stats(arena).requested_bytes == live_bytes);
    }

    for (size_t i = 0; i < 48; i++) {
        arena_free(arena, slots[i].ptr);
    }
    check_restored(arena, capacity);
    arena_destroy(arena);
}

int main(void)
{
    test_limits_and_alignment();
    puts("ok - limits and alignment");
    test_first_fit_and_coalescing();
    puts("ok - first fit and coalescing");
    test_calloc_and_realloc();
    puts("ok - calloc and realloc");
    stress(UINT32_C(0x12345678));
    stress(UINT32_C(0xdeadbeef));
    stress(UINT32_C(0x31415926));
    puts("ok - randomized stress (3 seeds, 15,000 operations)");
    return EXIT_SUCCESS;
}
