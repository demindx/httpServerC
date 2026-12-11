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

struct Dict {
  DictEntry *entries;

  MemoryArena *arena;

  size_t capacity;
  size_t len;
};

static uint64_t hashKey(char *key);

DictStatus dictInsert(Dict *self, char *key, void *value) {
  uint64_t hash = hashKey(key);
  size_t index = (size_t)(hash & (uint64_t)(self->capacity - 1));

  while (self->entries[index].key != NULL) {
    if (strcmp(self->entries[index].key, key) == 0) {
      self->entries[index].value = value;
      return DICT_OK;
    }

    index++;

    if (index >= self->capacity) {
      index = 0;
    }
  }

  DictEntry *entry = &self->entries[index];

  entry->key = arenaStrdup(self->arena, key);
  if (!entry->key) {
    return DICT_ERROR;
  }

  entry->value = value;
  self->len++;

  return DICT_OK;
}

void *dictGet(Dict *self, char *key) {
  uint64_t hash = hashKey(key);
  size_t index = (size_t)(hash & (uint64_t)(self->capacity - 1));

  while (self->entries[index].key != NULL) {
    if (strcmp(self->entries[index].key, key) == 0) {
			return self->entries[index].value;
    }

    index++;

    if (index >= self->capacity) {
      index = 0;
    }
  }

	return NULL;
}

DictStatus dictDelete(Dict *self, char *key) { 
	// TODO: dictDelete
	return DICT_ERROR;
}

static uint64_t hashKey(char *key) {
  uint64_t hash = FNV_OFFSET;

  for (const char *p = key; *p; ++p) {
    hash ^= (uint64_t)(unsigned char)(*p);
    hash *= FNV_PRIME;
  }

  return hash;
}

void dictPrint(Dict *self) {
  printf("Dict: \n");
  for (size_t i = 0; i < self->capacity; ++i)
    if (self->entries[i].key != NULL)
      printf("\t%ld %s:%s\n", i, self->entries[i].key,
             (char *)self->entries[i].value);
}

Dict *createDict(MemoryArena *arena, size_t capacity) {
  Dict *dict = (Dict *)arenaPush(arena, sizeof(Dict), false);
  if (!dict) {
    return NULL;
  }

  dict->capacity = capacity;
  dict->len = 0;

  dict->arena = arena;

  dict->entries =
      (DictEntry *)arenaPush(arena, sizeof(DictEntry) * capacity, false);
  if (!dict->entries) {
    return NULL;
  }

  return dict;
}
