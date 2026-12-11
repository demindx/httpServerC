#include "core/arena.h"
#include <stdlib.h>
#include <string.h>

#define HEADER_SIZE (sizeof(MemoryArena))
#define PAGE_SIZE (sizeof(void *))
#define ALIGN_POW(n, p) (((n) + (p) - 1) & ~((p) - 1))
#define MIN(a, b) ((a) > (b) ? (b) : (a))

struct MemoryArena {
  size_t capacity;
  size_t pos;
};

MemoryArena *arenaCreate(size_t capacity) {
  MemoryArena *arena = (MemoryArena *)malloc(HEADER_SIZE + capacity);
  if (!arena) {
    return NULL;
  }

  arena->capacity = capacity;
  arena->pos = HEADER_SIZE;

  return arena;
}

void *arenaPush(MemoryArena *arena, size_t size, bool non_zero) {
  if (!arena) {
    return NULL;
  }

  size_t aligned_pos = ALIGN_POW(arena->pos, PAGE_SIZE);
  size_t new_pos = aligned_pos + size;

  if (new_pos > arena->capacity) {
    return NULL;
  }

  arena->pos = new_pos;

  void *out = (void *)arena + aligned_pos;

  if (!non_zero) {
    memset(out, 0, size);
  }

  return out;
}

void arenaPop(MemoryArena *arena, size_t size) {
  if (!arena) {
    return;
  }

  arena->pos -= MIN(size, arena->pos - HEADER_SIZE);
}

void arenaClear(MemoryArena *arena) {
  if (!arena) {
    return;
  }
  arena->pos = HEADER_SIZE;
}

void arenaFree(MemoryArena *arena) {
  if (!arena) {
    return;
  }

  free(arena);
}

char *arenaStrdup(MemoryArena *arena, char *string) {
	size_t string_len = strlen(string) + 1;
	char *str = (char *)arenaPush(arena, string_len, false);

	if (str != NULL) {
		memcpy(str, string, string_len);
	}

	return str;
}
