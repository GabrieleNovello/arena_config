#include <stdio.h>
#include <stdint.h>

#include "arena.h"

int main(void)
{
    uint8_t buf[256];
    Arena arena;

    arena_init(&arena, buf, sizeof(buf));

    void *p1 = arena_alloc(&arena, 8u, 1u);
    void *p2 = arena_alloc(&arena, 8u, 8u);
    void *p3 = arena_alloc(&arena, 8u, 16u);

    printf("p1=%p\n", p1);
    printf("p2=%p (mod 8 = %llu)\n", p2, (unsigned long long)((uintptr_t)p2 % 8u));
    printf("p3=%p (mod 16 = %llu)\n", p3, (unsigned long long)((uintptr_t)p3 % 16u));
    printf("used=%zu\n", arena_used(&arena));

    arena_reset(&arena);
    printf("used after reset=%zu\n", arena_used(&arena));

    return 0;
}
