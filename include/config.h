#ifndef CONFIG_H
#define CONFIG_H

#include <stdbool.h>

#include "arena.h"


typedef struct ConfigEntry
{
    char *key;
    char *value;
    struct ConfigEntry *next;
} ConfigEntry;


typedef struct Config
{
    ConfigEntry *head;
} Config;


void config_init(Config *config);


bool config_parse_file(Config *config, Arena *arena, const char *path);


const char *config_get(const Config *config, const char *key);


#endif
