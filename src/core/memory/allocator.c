#include "allocator.h"

#include <stdint.h>
#include <string.h>
#include <stdlib.h>

/**
 * Create a new arena allocator with given
 * size in bytes.
 *
 * If size can't be allocated, returned arena
 * will have size 0 and nothing can be allocated
 * into it.
 *
 */
Arena arena_create(unsigned int size) {
    Arena arena = {.size = size, .used = 0};
    arena.base = (uint8_t*)malloc(size);
    if (!arena.base) arena.size = 0;
    return arena;
}

/**
 * Completely destroy arena allocator and free
 * its memory. Base pointer is also nullified
 * to prevent "use after free".
 *
 */
void arena_destroy(Arena* arena) {
    if (arena->base) {
        free(arena->base);
        arena->base = NULL;
    }

    arena->size = 0;
    arena->used = 0;
}

/**
 * Allocate given number of bytes using given
 * allocator instance.
 *
 * If OOM, allocator will return NULL pointer. If not,
 * allocator will return a memory pointer.
 *
 */
void* arena_alloc(Arena* arena, unsigned int size) {
    if (arena->used > arena->size - size) {
        return NULL;  // out of memory
    }

    void* ptr = arena->base + arena->used;
    arena->used += size;
    return ptr;
}

/**
 * Allocate given number of bytes using given
 * allocator instance and align.
 *
 * Allocating memory using alignment gets better
 * performance since CPU doesn't have to do any
 * weird offset calculation to get the pointer.
 *
 * If OOM, allocator will return NULL pointer. If not,
 * allocator will return a memory pointer.
 *
 */
void* arena_alloc_align(Arena* arena, unsigned int size, ArenaAlign align) {
    unsigned int mask = align - 1;
    unsigned int offset = (arena->used + mask) & ~mask;

    if (offset + size > arena->size)
        return NULL;  // out of memory

    void* ptr = arena->base + offset;
    arena->used = offset + size;
    return ptr;
}

/**
 * Frees memory on the arena allocator to given
 * "marker" (number of bytes).
 *
 * If marker is 0, the whole arena is reset and
 * can be reused for other things without needing
 * any "free" (e.g. arena_destroy) call.
 *
 */
void arena_reset(Arena* arena, unsigned int marker) {
    arena->used = marker;
}
