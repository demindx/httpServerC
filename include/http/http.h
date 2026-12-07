#pragma once

#include "core/arena.h"
#include "core/dict.h"
#include "status.h"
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

typedef struct Response {
  char *version;
  HttpStatus status;

  Dict *header;

  char *body;
} Response;

typedef struct {
  HttpMethod method;
  char *uri;
  char *version;

  Dict *header;

  char *body;
} Request;

Request *readRequest(MemoryArena *arena, Stream *stream);
Response *createResponse(MemoryArena *arena);

void printRequest(Request *request);
