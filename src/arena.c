#include "arena.h"

#include <stdint.h>


static bool is_power_of_two(size_t x)
{
    return (x != 0u) && ((x & (x - 1u)) == 0u);
}


void arena_init(Arena *arena, void *base, size_t size)
{
    if (arena == NULL)
    {
        return;
    }

    if ((base == NULL) || (size == 0u))
    {
        arena->base = NULL;
        arena->size = 0u;
        arena->offset = 0u;
        return;
    }

    arena->base = (unsigned char *)base;
    arena->size = size;
    arena->offset = 0u;
}


void *arena_alloc(Arena *arena, size_t size, size_t align)
{
    if (arena == NULL)
    {
        return NULL; // invalid arena handle
    }

    if (size == 0u)
    {
        return NULL; // zero-size allocation is nonsensical
    }

    if (!is_power_of_two(align))
    {
        return NULL; // alignment must be power of two
    }

    if (arena->base == NULL)
    {
        return NULL; // arena uninitialized
    }

    if (arena->offset > arena->size)
    {
        return NULL; // arena state corrupted / overflowed
    }


    uintptr_t cur = (uintptr_t)(arena->base + arena->offset); // current allocation address as integer
    uintptr_t mask = (uintptr_t)(align - 1u); // bitmask for alignment
    uintptr_t aligned = (cur + mask) & ~mask; // round cur to next multiple of align

    size_t padding = (size_t)(aligned - cur);


    if (padding > (arena->size - arena->offset)) // checking for overflow (offset + padding + size <= arena's size)
    {
        return NULL;
    }


    size_t new_offset = arena->offset + padding; // moving cursor to aligned position

    if (size > (arena->size - new_offset)) // allocation fits remaining arena space
    {
        return NULL;
    }


    void *out = (void *)(arena->base + new_offset);
    arena->offset = new_offset + size;

    return out;

}


void arena_reset(Arena *arena)
{
    if (arena == NULL)
    {
        return;
    }

    arena->offset = 0u;
}

size_t arena_used(const Arena *arena)
{
    if (arena == NULL)
    {
        return 0u;
    }

    return arena->offset;
}
