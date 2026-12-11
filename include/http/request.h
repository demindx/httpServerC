#pragma once

#include "core/dict.h"
#include <stddef.h>

typedef struct {
	NoCaseDict *headers;

	size_t contentLength;
	char *body;
} Request;
