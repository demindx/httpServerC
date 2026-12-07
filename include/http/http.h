#pragma once

#include "core/arena.h"
#include "core/dict.h"
#include "http/status.h"
#include "net/stream.h"

#define METHODS_LENGTH 10

typedef enum {
  GET = 0,
  POST,
  PUT,
  PATCH,
  DELETE,
  HEAD,
  OPTIONS,
  CONNECT,
  TRACE,
  QUERY
} HttpMethod;

extern char *methods[];

typedef struct {
  HttpMethod method;
  char *uri;
  char *version;

  Dict *header;

  char *body;
} Request;

Request *readRequest(MemoryArena *arena, Stream *stream);

void printRequest(Request *request);
