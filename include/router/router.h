#pragma once

#include "http/response.h"
#include "http/request.h"


typedef Response *(RouteHandler)(Request *);

