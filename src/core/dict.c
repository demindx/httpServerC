#include "core/dict.h"
#include "core/arena.h"
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

typedef struct d_node{
  char *key;
  void *value;

  struct d_node *next;

} d_node;

struct Dict {
  size_t capacity;
  size_t len;

  MemoryArena *arena;

  d_node **buckets;
};

int hashFunction(size_t capacity, char *key);

Dict *createDict(MemoryArena *arena, size_t capacity) {
  if (!arena) {
    return NULL;
  }

  Dict *dict = (Dict *)arenaPush(arena, sizeof(Dict), false);

  if (!dict) {
    return NULL;
  }

  dict->arena = arena;
  dict->capacity = capacity;
  dict->len = 0;
  dict->buckets =
      (d_node **)arenaPush(arena, sizeof(d_node *) * capacity, false);

  if (!dict->buckets) {
    arenaPop(arena, sizeof(Dict));
    return NULL;
  }

  return dict;
}

void dictInsert(Dict *dict, const char *key, size_t value_size, void *value) {
  int index = hashFunction(dict->capacity, (char *)key);

  d_node *bucket = dict->buckets[index];

  while (bucket) {
    if (strcmp(bucket->key, key) == 0) {
      break;
    }

    if (!bucket->next) {
      break;
    }

    bucket = bucket->next;
  }

  if (bucket && strcmp(bucket->key, key) != 0 && !bucket->next) {
    bucket->next = (d_node *)arenaPush(dict->arena, sizeof(d_node), false);
    if (!bucket->next) {
      fprintf(stderr, "ERROR(Dict): while alocating bucket node\n");
      exit(EXIT_FAILURE);
    }
    bucket = bucket->next;
  } else if (!bucket) {
    bucket = (d_node *)arenaPush(dict->arena, sizeof(d_node), false);
    if (!bucket) {
      fprintf(stderr, "ERROR(Dict): while alocating bucket node\n");
      exit(EXIT_FAILURE);
    }
  }

  if (!bucket->key) {
    bucket->key = arenaStrdup(dict->arena, (char *)key);
    if (!bucket->key) {
      fprintf(stderr, "ERROR(Dict): while duplicating str\n");
      exit(EXIT_FAILURE);
    }

    bucket->value = arenaPush(dict->arena, value_size, false);
		memcpy(bucket->value, value, value_size);
  } else {
    memcpy(bucket->value, value, value_size);
  }

  if (!bucket->value) {
    fprintf(stderr, "ERROR(Dict): while copy string\n");
    exit(EXIT_FAILURE);
  }

  if (!dict->buckets[index]) {
    dict->buckets[index] = bucket;
  }
}

void dictDelete(Dict *dict, const char *key) {
  int index = hashFunction(dict->capacity, (char *)key);

  d_node *ptr = dict->buckets[index];

  if (!ptr) {
    fprintf(stderr, "ERROR(Dict): %s not in dict\n", key);
  }

  if (!ptr->next && strcmp(ptr->key, key) == 0) {
    dict->buckets[index] = NULL;
    return;
  }

  d_node *prev = NULL;

  while (ptr->next) {
    if (strcmp(ptr->key, key) == 0) {
      prev->next = ptr->next;
      return;
    }

    prev = ptr;
    ptr = ptr->next;
  }

  fprintf(stderr, "ERROR(Dict): %s not in dict\n", key);
}

void *dictGet(Dict *dict, const char *key) {
	d_node *ptr = dict->buckets[hashFunction(dict->capacity, (char *)key)];

	while (ptr) {
		if (strcmp(ptr->key, key) == 0) {
			return ptr->value;
		}

		ptr = ptr->next;
	}

	fprintf(stderr, "ERROR(Dict): %s not in dict\n", key);

	return NULL;
}

void dictPrint(Dict *dict) {
  fprintf(stderr, "Dict: \n");
  for (size_t i = 0; i < dict->capacity; ++i) {
    if (dict->buckets[i] != NULL) {
      d_node *ptr = dict->buckets[i];

      while (ptr) {
        fprintf(stderr, "\t%s:%s\n", ptr->key, (char *)ptr->value);

        ptr = ptr->next;
      }
    }
  }
}

int hashFunction(size_t capacity, char *key) {
  int res = 0;

  for (size_t i = 0; key[i] != '\0'; ++i) {
    res += key[i];
  }

  return res % capacity;
}
