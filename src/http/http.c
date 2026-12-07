#include <string.h>

#include "http/http.h"


#define BUFF_SIZE 8192

char *methods[] = {"GET",  "POST",    "PUT",     "PATCH", "DELETE",
                   "HEAD", "OPTIONS", "CONNECT", "TRACE", "QUERY"};


int parseHttpMethod(char *buff) {
  for (int i = 0; i < METHODS_LENGTH; ++i) {
    if (strcmp(buff, methods[i]) == 0) {
      return i;
    }
  }

  return -1;
}


HttpMethod getMethod(const char *method) {
  for (int i = 0; i <= METHODS_LENGTH; ++i) {
    if (strcmp(method, methods[i]) == 0) {
      return i;
    }
  }

  return -1;
}
