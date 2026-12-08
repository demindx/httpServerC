#include <assert.h>
#include <pthread.h>
#include <signal.h>
#include <stdbool.h>
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <unistd.h>

#include <arpa/inet.h>
#include <netinet/in.h>
#include <sys/socket.h>

#include "net/server.h"
#include "core/arena.h"
#include "http/response.h"
#include "router/router.h"
#include "net/stream.h"
#include "http/parser.h"

#define BUFF_SIZE 8192

struct HttpServer {
  int socket;

  struct sockaddr_in addr;
  Router *router;
};

struct HandleParam {
  int client_fd;
  HttpServer *server;
};

sig_atomic_t shouldRun = 1;


void sigHandler(int signal) {
	if (signal != SIGINT) {
		return;
	}

	fprintf(stderr, "SIGINT Encountered stoping server.\n");
	if (shouldRun) {
		shouldRun = 0;
	}
}

static void *handle(void *arg) {
  struct HandleParam *params = (struct HandleParam *)arg;

  MemoryArena *arena = createArena(MiB(5));
  if (arena == NULL) {
    return 0;
  }

  if (!params->server)
    return 0;

  if (params->client_fd <= 0)
    return 0;

  fprintf(stdout, "[%02lx]: handling a connection\n", pthread_self());
  fflush(stdout);

  bool run = true;

  while (run) {
    Stream *stream = createStream(arena, params->client_fd);

    Request *request = readRequest(arena, stream);

    printRequest(request);

    if (!request)
      continue;

    Response response = callRouteHandler(request, params->server->router);

		fprintf(stderr, "[%02lx]: response: %s", pthread_self(), response.body);

    run = false;
  }

  close(params->client_fd);
  arenaFree(arena);
  fprintf(stdout, "[%02lx] connection closed\n", pthread_self());
  return 0;
}

HttpServer *createServer(char *addr, int port) {
  if (addr == NULL) {
    fprintf(stderr, "Incorrect address\n");
    return NULL;
  }

  if (port < 1024 || port > 65535) {
    fprintf(stderr, "Incorrect port\n");
    return NULL;
  }

  HttpServer *server = (HttpServer *)malloc(sizeof(HttpServer));
  if (server == NULL) {
    perror("Error while allocating HttpServer: ");
    return NULL;
  }

  if ((server->socket = socket(AF_INET, SOCK_STREAM, 0)) == -1) {
    perror("Error while creating socket: ");
    free(server);
    return NULL;
  }

  server->addr.sin_family = AF_INET;
  server->addr.sin_port = htons(port);
  server->addr.sin_addr.s_addr = inet_addr(addr);

  if (server->addr.sin_addr.s_addr == INADDR_NONE) {
    fprintf(stderr, "Invalid inet address\n");
    free(server);
    return NULL;
  }

  if (bind(server->socket, (struct sockaddr *)&server->addr,
           sizeof(server->addr)) != 0) {
    perror("Error while binding socket: ");
    close(server->socket);
    free(server);
    return NULL;
  }

  if (listen(server->socket, 10) != 0) {
    perror("Error while trying to listen socket: ");
    close(server->socket);
    free(server);
    return NULL;
  }

  return server;
}

void setRouter(HttpServer *server, Router *router) {
  if (router == NULL) {
    return;
  }

  server->router = router;
}

void serve(HttpServer *server) {
  int client_fd;
  struct sockaddr_in client_addr;
  socklen_t client_addr_len = sizeof(client_addr);
  memset(&client_addr, 0, sizeof(client_addr));

	signal(SIGINT, sigHandler);

  while (shouldRun) {
    if ((client_fd = accept(server->socket, (struct sockaddr *)&client_addr,
                            &client_addr_len)) < 0) {

      perror("Error while accepting connection: ");
      break;
    }

    struct HandleParam args;
    args.client_fd = client_fd;
    args.server = server;

    pthread_t thread = {0};
    pthread_create(&thread, 0, handle, &args);
  }
}

void freeServer(HttpServer *server) {
	if (server == NULL) {
		return;
	}
	freeRouter(server->router);
	free(server);
}
