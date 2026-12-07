#pragma once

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

HttpMethod getMethod(const char *method);
