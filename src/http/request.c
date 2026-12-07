#include <stdio.h>

#include "http/request.h"

void printRequest(Request *request) {
  fprintf(stderr, "Request: \n");
  fprintf(stderr, "\tUri: %s\n", request->uri);
  fprintf(stderr, "\tVersion: %s\n", request->version);

	dictPrint(request->header);

  fprintf(stderr, "\tBody: %s\n", request->body);
}
