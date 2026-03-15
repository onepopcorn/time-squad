#ifndef _ALLOCATOR_H
#define _ALLOCATOR_H

#include <stdint.h>
#include "core/types.h"

#define KiB(x) (x * (1ULL << 10))
#define MiB(x) (x * (1ULL << 20))
#define GiB(x) (x * (1ULL << 30))

struct Arena {
    uint8_t* base;      // pointer to memory block
    unsigned int size;  // total size
    unsigned int used;  // bytes used
};

typedef enum {
    A_ALIGN_4 = 4,
    A_ALIGN_8 = 8,
    A_ALIGN_16 = 16,

} ArenaAlign;

Arena arena_create(unsigned int size);
void arena_destroy(Arena* arena);
void* arena_alloc(Arena* arena, unsigned int size);
void* arena_alloc_align(Arena* arena, unsigned int size, ArenaAlign align);
void arena_reset(Arena* arena, unsigned int marker);

#endif  // _ALLOCATOR_H