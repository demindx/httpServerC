#include "app/app.h"
#include "core/arena.h"
#include "core/dict.h"
#include "http/http.h"
#include "net/server.h"
#include "http/status.h"
#include <stdio.h>
#include <string.h>

Response test_handler(Request *request) {
  printf("Hello from handler\n");
  fflush(stdout);

  return (Response){
		.body = "TEST BODY!!!!",
		.status = HTTP_OK_200,
	};
}

Response test_hello(Request *request) {
  printf("HELLO YOLOO\n");
  fflush(stdout);

  return (Response){
		.body = "HELLO WORLD!!!!",
		.status = HTTP_OK_200,
	};
}

int main() {
	//  MemoryArena *arena = createArena(MiB(2));
	//
	//  Dict *dict = createDict(arena, 30);
	//
	//  dictInsert(dict, "test", 4, "test");
	//  dictInsert(dict, "testing", 4, "test");
	//
	//  dictPrint(dict);
	//  dictDelete(dict, "tset");
	//  dictPrint(dict);
	//
	// char *value = dictGet(dict, "testing");
	// printf("Value: %s\n", value);
  // HttpServer *server = createServer("127.0.0.1", 8082);
  // if (server == NULL) {
  // 	fprintf(stderr, "Failed to create server\n");
  // 	return 1;
  // }
	App *app = createApp("127.0.0.1", 8082);
	if (!app) {
		fprintf(stderr, "Failed to initialize app\n");
		return -1;
	}

  Router *router = createRouter();
  if (router == NULL) {
  	fprintf(stderr, "Failed to create router\n");
  	return 1;
  }

  registerRoute(router, POST, "/test", test_handler);
  registerRoute(router, GET, "/hello", test_hello);

	setAppRouter(app, router);

	serveApp(app);

	freeApp(app);

  return 0;
}
