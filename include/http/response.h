#pragma once

#include "http/status.h"
#include "core/dict.h"

typedef struct {
  char *version;
	HttpStatus status;

  Dict *header;

  char *body;
} Response;
