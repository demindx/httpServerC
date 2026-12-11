#pragma once

#include "core/arena.h"

typedef enum DictStatus { DICT_OK = 0, DICT_ERROR = 1 } DictStatus;

typedef struct DictVTableS DictVTable;

typedef struct Dict {
  DictVTable *vtable;

	void *opaqueData;
} Dict;

typedef struct DictVTableS {
  DictStatus (*dictInsert)(Dict *self, char *key, char *value);

  void *(*dictGet)(Dict *self, char *key);

  DictStatus (*dictDelete)(Dict *self, char *key);

  void (*dictPrint)(Dict *self);
} DictVTable;

typedef struct NoCaseDict {
	struct Dict;
} NoCaseDict;

Dict *createDict(MemoryArena *arena, size_t capacity);

NoCaseDict *createNoCaseDict(MemoryArena *arena, size_t capacity);
