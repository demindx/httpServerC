#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#include "router/router.h"
#include "http/request.h"
#include "http/response.h"
#include "http/http.h"

struct Router {
  Route *routes;
};

struct Route {
  HttpMethod method;
  char *uri;

  Response (*handler)(Request *);
  struct Route *next;
};

Route *getRouteByUri(Router *router, char *uri);

Route *createRoute(HttpMethod method, char *uri,
                   Response (*handler)(Request *)) {
  if (uri == NULL) {
    fprintf(stderr, "Incorrect uri\n");
    return NULL;
  }

  if (handler == NULL) {
    fprintf(stderr, "Handler is NULL\n");
    return NULL;
  }

  Route *route = (Route *)malloc(sizeof(Route));

  if (route == NULL) {
    perror("Error while allocating route: ");
    return NULL;
  }

  route->uri = strdup(uri);
  if (route->uri == NULL) {
    perror("Error while copy uri to route: ");
    free(route);
    return NULL;
  }

  route->handler = handler;
  route->method = method;

  return route;
}

Router *createRouter() {
  Router *router = (Router *)malloc(sizeof(Router));
  if (router == NULL) {
    perror("Error while allocating Router: ");
    return NULL;
  }

  router->routes = NULL;

  return router;
}

int registerRoute(Router *router, HttpMethod method, char *uri,
                  Response (*handler)(Request *)) {
  if (router == NULL) {
    fprintf(stderr, "Router cannot be NULL\n");
    return 0;
  }

  if (uri == NULL) {
    fprintf(stderr, "Incorrect uri\n");
    return 0;
  }

  if (handler == NULL) {
    fprintf(stderr, "Handler is NULL\n");
    return 0;
  }

  if (router->routes == NULL) {
    router->routes = createRoute(method, uri, handler);

    return 0;
  }

  Route *ptr = router->routes;

  while (ptr->next != NULL) {
    ptr = ptr->next;
  }

  ptr->next = createRoute(method, uri, handler);

  return 1;
}

void freeRouter(Router *router) {
  Route *route = router->routes;

  while (route != NULL) {
    Route *tmp = route;
    route = route->next;
    free(tmp->uri);
    free(tmp);
  }

  free(router);
}

Route *getRouteByUri(Router *router, char *uri) {
  Route *route = router->routes;

  while (route != NULL) {
    Route *tmp = route;
    route = route->next;

    if (strcmp(tmp->uri, uri) == 0) {
      return tmp;
    }
  }

  return NULL;
}

Response callRouteHandler(Request *request, Router *router) {
  Route *route = getRouteByUri(router, request->uri);

  fprintf(stderr, "Methods %d:%d\n", request->method, route->method);

  if (request->method != route->method) {
    fprintf(stderr, "ERROR: bad request method");
    return (Response){};
  }

  return route->handler(request);
}
