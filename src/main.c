#include "core/arena.h"
#include "core/dict.h"

int main(void) {
	MemoryArena *arena = arenaCreate(MiB(2));

	Dict *dict = createDict(arena, 128);

	dict->vtable->dictInsert(dict, "test", "test");
	dict->vtable->dictInsert(dict, "testing", "test");
	dict->vtable->dictInsert(dict, "test1", "test");

	dict->vtable->dictPrint(dict);

	arenaFree(arena);

	return 0;
}
