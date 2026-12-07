#pragma once

#include "http/request.h"
#include "net/stream.h"
#include "core/dict.h"


Request *readRequest(MemoryArena *arena, Stream *stream);
void readHeader(Stream *stream, Dict *header);
