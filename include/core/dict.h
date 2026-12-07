#pragma once

#include "core/arena.h"

typedef struct Dict Dict;

Dict *createDict(MemoryArena *arena, size_t capacity);

void dictInsert(Dict *dict, const char *key, size_t value_size, void *value);
void dictDelete(Dict *dict, const char *key);
void *dictGet(Dict *dict, const char *key);

void dictPrint(Dict *dict);
