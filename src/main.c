#include <stdio.h>
#include <stdint.h>

#include "arena.h"
#include "config.h"


static void print_lookup(const Config *cfg, const char *k)
{
    const char *v = config_get(cfg, k);
    if (v == NULL)
    {
        printf("%s = <missing>\n", k);
        return;
    }

    printf("%s = %s\n", k, v);
}


int main(void)
{
    static uint8_t buf[64u * 1024u];

    Arena arena;
    Config cfg;

    arena_init(&arena, buf, sizeof(buf));
    config_init(&cfg);

    printf("used before parse=%zu\n", arena_used(&arena));

    if (!config_parse_file(&cfg, &arena, "tests/config_example.txt"))
    {
        printf("parse failed\n");
        return 1;
    }

    printf("used after parse=%zu\n", arena_used(&arena));

    print_lookup(&cfg, "host");
    print_lookup(&cfg, "port");
    print_lookup(&cfg, "missing_key");

    arena_reset(&arena);
    config_init(&cfg);

    printf("used after reset=%zu\n", arena_used(&arena));

    if (!config_parse_file(&cfg, &arena, "tests/config_example.txt"))
    {
        printf("parse failed after reset\n");
        return 1;
    }

    printf("used after reparse=%zu\n", arena_used(&arena));

    return 0;
}
