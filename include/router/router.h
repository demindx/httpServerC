#pragma once
#include "http/http.h"
#include "http/response.h"
#include "http/request.h"

typedef struct Router Router;

typedef struct Route Route;

Router *createRouter();
int registerRoute(Router *router, HttpMethod method, char *uri,
                  Response (*handler)(Request *));
void freeRouter(Router *router);

Response callRouteHandler(Request *request, Router *router);
