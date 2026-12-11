#pragma once


#include <stddef.h>
#include <stdint.h>
#include <stdbool.h>

#define MiB(n) ((uint64_t)(n) << 20)

typedef struct MemoryArena MemoryArena;

MemoryArena *arenaCreate(size_t capacity);

void *arenaPush(MemoryArena *arena, size_t size, bool non_zero);

void arenaPop(MemoryArena *arena, size_t size);

void arenaClear(MemoryArena *arena);

void arenaFree(MemoryArena *arena);

char *arenaStrdup(MemoryArena *arena, char *string);
