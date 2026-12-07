#pragma once

#include "core/arena.h"
#include "core/dict.h"
#include "http/http.h"

typedef struct {
	HttpMethod method;
	char *version;
	char *uri;

	Dict *header;

	char *body;
} Request;

Request *createRequest(MemoryArena *arena);
void printRequest(Request *request);
