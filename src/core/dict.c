#include "core/dict.h"
#include "core/arena.h"
#include <stdint.h>
#include <stdio.h>
#include <string.h>

#define FNV_OFFSET 14695981039346656037UL
#define FNV_PRIME 1099511628211UL

typedef struct DictEntry {
  char *key;
  void *value;
} DictEntry;

typedef struct DictOpaque {
  DictEntry *entries;

  MemoryArena *arena;

  size_t capacity;
  size_t len;
} DictOpaque;

struct NoCaseDict {
  struct Dict;
};
static uint64_t hashKey(char *key);

DictStatus dictInsert(Dict *self, char *key, char *value) {
	DictOpaque *opaque = (DictOpaque *)self->opaqueData;
  uint64_t hash = hashKey(key);
  size_t index = (size_t)(hash & (uint64_t)(opaque->capacity - 1));

  while (opaque->entries[index].key != NULL) {
    if (strcmp(opaque->entries[index].key, key) == 0) {
      opaque->entries[index].value = value;
      return DICT_OK;
    }

    index++;

    if (index > opaque->capacity) {
      index = 0;
    }
  }

  DictEntry *entry = &opaque->entries[index];

  entry->key = arenaStrdup(opaque->arena, key);
  if (!entry->key) {
    return DICT_ERROR;
  }

  entry->value = value;
	opaque->len++;

  return DICT_OK;
}

DictStatus noCaseDictInsert(Dict *self, char *key, char *value) {

  return DICT_OK;
}

void *dictGet(Dict *self, char *key) { return NULL; }

DictStatus dictDelete(Dict *self, char *key) { return DICT_OK; }

static uint64_t hashKey(char *key) {
  uint64_t hash = FNV_OFFSET;

  for (const char *p = key; *p; ++p) {
    hash ^= (uint64_t)(unsigned char)(*p);
    hash *= FNV_PRIME;
  }

  return hash;
}

void dictPrint(Dict *self) {
	DictOpaque *data = (DictOpaque *)self->opaqueData;
  printf("Dict: \n");
  for (size_t i = 0; i < data->capacity; ++i)
    if (data->entries[i].key != NULL)
      printf("\t%ld %s:%s\n", i, data->entries[i].key,
             (char *)data->entries[i].value);
}

static DictVTable vtable = {.dictInsert = dictInsert,
                            .dictGet = dictGet,
                            .dictDelete = dictDelete,
                            .dictPrint = dictPrint};

static DictVTable noCaseDictVTable = {.dictInsert = noCaseDictInsert,
                                      .dictGet = dictGet,
                                      .dictDelete = dictDelete,
                                      .dictPrint = dictPrint};

NoCaseDict *createNoCaseDict(MemoryArena *arena, size_t capacity) {
  Dict *dict = createDict(arena, capacity);
  dict->vtable = &noCaseDictVTable;

  return (NoCaseDict *)dict;
}

Dict *createDict(MemoryArena *arena, size_t capacity) {
  Dict *dict = (Dict *)arenaPush(arena, sizeof(Dict), false);
  if (!dict) {
    return NULL;
  }

	dict->opaqueData = arenaPush(arena, sizeof(DictOpaque), false);
	if (!dict->opaqueData) {
		arenaPop(arena, sizeof(Dict));
		return NULL;
	}

  dict->vtable = &vtable;

  DictOpaque *opaque = (DictOpaque *)dict->opaqueData;

  opaque->capacity = capacity;
  opaque->len = 0;

  opaque->arena = arena;

  opaque->entries =
      (DictEntry *)arenaPush(arena, sizeof(DictEntry) * capacity, false);
  if (!opaque->entries) {
    return NULL;
  }

  return dict;
}
