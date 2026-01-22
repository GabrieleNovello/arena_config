#include "config.h"

#include <ctype.h>
#include <stddef.h>
#include <stdio.h>
#include <string.h>


void config_init(Config *config)
{
    if (config == NULL)
    {
        return;
    }

    config->head = NULL;
}


static char *trim_in_place(char *s)
{
    if (s == NULL)
    {
        return NULL;
    }

    while ((*s != '\0') && isspace((unsigned char)*s))
    {
        ++s;
    }

    if (*s == '\0')
    {
        return s;
    }

    char *end = s + strlen(s) - 1u;

    while ((end > s) && isspace((unsigned char)*end))
    {
        *end = '\0';
        --end;
    }

    return s;
}


static bool is_comment_or_empty(const char *s)
{
    if (s == NULL)
    {
        return true;
    }

    return (*s == '\0') || (*s == '#');
}


static char *arena_strdup(Arena *arena, const char *s)
{
    if ((arena == NULL) || (s == NULL))
    {
        return NULL;
    }

    size_t n = strlen(s) + 1u;

    /* NOTE: zero-length strings still allocate 1 byte for '\0' */
    char *out = (char *)arena_alloc(arena, n, 1u);
    if (out == NULL)
    {
        return NULL;
    }

    memcpy(out, s, n);
    return out;
}


bool config_parse_file(Config *config, Arena *arena, const char *path)
{
    if ((config == NULL) || (arena == NULL) || (path == NULL))
    {
        return false;
    }

    FILE *f = fopen(path, "r");
    if (f == NULL)
    {
        return false;
    }

    char line[1024];

    while (fgets(line, (int)sizeof(line), f) != NULL)
    {

        if ((strchr(line, '\n') == NULL) &&
            (strchr(line, '\r') == NULL) &&
            !feof(f))
        {
            fclose(f);
            return false;
        }

        size_t len = strlen(line);

        while ((len > 0u) &&
               ((line[len - 1u] == '\n') || (line[len - 1u] == '\r')))
        {
            line[len - 1u] = '\0';
            --len;
        }

        char *s = trim_in_place(line);
        if (is_comment_or_empty(s))
        {
            continue;
        }

        char *eq = strchr(s, '=');
        if (eq == NULL)
        {
            continue;
        }

        *eq = '\0';

        char *key = trim_in_place(s);
        char *val = trim_in_place(eq + 1u);

        if ((key == NULL) || (*key == '\0'))
        {
            continue;
        }

        ConfigEntry *e =
            (ConfigEntry *)arena_alloc(arena,
                                       sizeof(ConfigEntry),
                                       _Alignof(ConfigEntry));
        if (e == NULL)
        {
            fclose(f);
            return false;
        }

        e->key = arena_strdup(arena, key);
        if (e->key == NULL)
        {
            fclose(f);
            return false;
        }

        e->value = arena_strdup(arena, (val != NULL) ? val : "");
        if (e->value == NULL)
        {
            fclose(f);
            return false;
        }

        /* last-wins policy: insert at head */
        e->next = config->head;
        config->head = e;
    }

    fclose(f);
    return true;
}


const char *config_get(const Config *config, const char *key)
{
    if ((config == NULL) || (key == NULL))
    {
        return NULL;
    }

    for (const ConfigEntry *e = config->head; e != NULL; e = e->next)
    {
        if ((e->key != NULL) && (strcmp(e->key, key) == 0))
        {
            return e->value;
        }
    }

    return NULL;
}
