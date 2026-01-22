
#ifndef ARENA_H
#define ARENA_H

#include <stddef.h>
#include <stdbool.h>


typedef struct Arena
{
    unsigned char *base;
    size_t size;
    size_t offset;
} Arena;


void arena_init(Arena *arena, void *base, size_t size);

/* Note
    - ensure alignment : nonzero and power of two
    - return NULL on out of memory or bad align
*/
void *arena_alloc(Arena *arena, size_t size, size_t align);


void arena_reset(Arena *arena);


size_t arena_used(const Arena *arena);


#endif
