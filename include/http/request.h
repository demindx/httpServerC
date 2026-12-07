#pragma once

#include "core/dict.h"

typedef struct {
	char *version;
	char *uri;

	Dict *header;

	char *body;
} Request;
