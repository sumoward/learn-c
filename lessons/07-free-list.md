# 7. From one region to a heap

Run `make && ./build/free-list`, then `make demo`. Follow
[free-list.c](../examples/free-list.c) and [arena.c](../src/arena.c).

The whole region starts with one free header. Every block has a header,
followed by some payload capacity. Zero requested bytes marks a free
block. The free list links only those free headers, in increasing address
order; the dump instead walks *all* blocks using their sizes.

1. `arena_malloc` looks for the first free block with enough capacity
   for the rounded-up request. `split_tail` creates a second block only
   when there's room for another header and an aligned payload.
2. `arena_free` recovers the header from the payload address.
   `insert_free` walks a pointer to a link (`Block **`) so the same
   assignment can update the list head or a previous block's next pointer.
3. The previous and next free blocks in that list aren't necessarily
   neighbors in memory. Merge only when one ends exactly where its
   neighbor starts; the absorbed header becomes payload again.

**Try it:** Change the 32-byte request to 64. Why does first fit now skip
the earlier hole? Look at the totals after freeing the guard. There's a
difference between *total* free bytes and the largest contiguous space you
can use. That's external fragmentation; padding and unusable space inside
a live block are internal fragmentation.
