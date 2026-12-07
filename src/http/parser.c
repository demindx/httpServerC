#include <ctype.h>
#include <stdio.h>
#include <string.h>

#include "core/arena.h"
#include "http/parser.h"

#define BUFF_SIZE 8192

int parseRequestLine(MemoryArena *arena, Stream *stream, Request *request);
int parseHeaderLine(Stream *stream, Dict *header);

void readHeader(Stream *stream, Dict *header) {
  int status;

  while (true) {
    status = parseHeaderLine(stream, header);

    if (status != 0) {
      break;
    }
  }
}

Request *readRequest(MemoryArena *arena, Stream *stream) {
  Request *request = (Request *)arenaPush(arena, sizeof(Request), false);
  request->header = createDict(arena, 100);
  if (request == NULL) {
    fprintf(stderr, "ERROR(readRequest): cannot alocate request\n");
    return NULL;
  }

  int status = parseRequestLine(arena, stream, request);
  if (status != 0) {
    fprintf(stderr,
            "ERROR(readRequest): error while parsing the request line: %d\n",
            status);
    return NULL;
  }

  readHeader(stream, request->header);

  char *endptr;
  char *value = dictGet(request->header, "content-length");
  if (value == NULL) {
    return request;
  }

  long contentLength;

  contentLength = strtol(value, &endptr, 10);
  if (endptr == value) {
    fprintf(stderr, "ERROR(readRequest): while converting the str to long.\n");
    return NULL;
  }

  request->body =
      (char *)arenaPush(arena, sizeof(char) * (contentLength + 1), false);
  if (!request->body) {
    fprintf(stderr, "ERROR(readRequest): while alocating body.\n");
    return NULL;
  }

  StreamStatus st;
  size_t readed = readFromStream(stream, request->body, contentLength, &st);
  if (readed == 0) {
    fprintf(stderr, "WARNING(readRequest): body is empty.\n");
  }

  if (st != STREAM_OK) {
    fprintf(stderr, "ERROR(readRequest): while reading the body.\n");
  }

  return request;
}

int parseRequestLine(MemoryArena *arena, Stream *stream, Request *request) {
  char line[BUFF_SIZE];

  if (consumeLine(stream, line, BUFF_SIZE) != STREAM_OK) {
    fprintf(stderr, "ERROR: consumeLine\n");
    return -1;
  }

  char *method = line;
  char *uri = strchr(line, ' ');
  if (uri == NULL) {
    return -1;
  }
  *uri++ = '\0';

  char *version = strchr(uri, ' ');
  if (version == NULL) {
    return -1;
  }
  *version++ = '\0';

  // strip the CRLF
  version[strlen(version) - 2] = '\0';

  request->method = getMethod(method);
  request->version = arenaStrdup(arena, version);
  request->uri = arenaStrdup(arena, uri);

  return 0;
}

int parseHeaderLine(Stream *stream, Dict *header) {
  char buff[BUFF_SIZE];

  StreamStatus status = consumeLine(stream, buff, BUFF_SIZE);

  if (status != STREAM_OK) {
    return status;
  }

  char *key = buff;
  char *value = strchr(buff, ' ');
  if (!value) {
    return -1;
  }

  *value++ = '\0';

  value[strlen(value) - 2] = '\0';

  key[strlen(key) - 1] = '\0';

  for (size_t i = 0; key[i] != '\0'; ++i) {
    key[i] = tolower(key[i]);
  }

  dictInsert(header, key, strlen(value), value);

  return 0;
}
