#pragma once

#include "core/arena.h"

typedef enum DictStatus { DICT_OK = 0, DICT_ERROR = 1 } DictStatus;

typedef struct Dict Dict;

Dict *createDict(MemoryArena *arena, size_t capacity);

DictStatus dictInsert(Dict *self, char *key, void *value);

void *dictGet(Dict *self, char *key);

DictStatus dictDelete(Dict *self, char *key);

void dictPrint(Dict *self);
