#pragma once

#include "status.h"

typedef struct {
  char *version;
	HttpStatus status;

  Dict *header;

  char *body;
} Response;
