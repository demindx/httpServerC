#include "core/arena.h"
#include "core/dict.h"
#include <stdio.h>

typedef struct TestStruct {
  size_t t;
  char *test;
} TestStruct;

int main(void) {
  MemoryArena *arena = arenaCreate(MiB(2));

  Dict *dict = createDict(arena, 128);

  dictInsert(dict, "test", &(TestStruct){.test = "Hello world", .t = 69});
  dictInsert(dict, "testing", "test");
  dictInsert(dict, "test1", "test");

  dictPrint(dict);

  arenaFree(arena);

  return 0;
}
