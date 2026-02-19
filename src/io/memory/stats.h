#ifndef _MEMORY_STATS_H
#define _MEMORY_STATS_H

typedef struct MemoryState {
    unsigned int available;
    unsigned int total;
} MemoryState;

void memory_get_stats(MemoryState* state);

#endif  // _MEMORY_STATS_H