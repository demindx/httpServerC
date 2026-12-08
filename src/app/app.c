#include <stdatomic.h>
#include <stdio.h>
#include <stdlib.h>

#include "app/app.h"
#include "net/server.h"


struct App {
	void *_app_state;

	HttpServer *_server;
};


App *createApp(char *addr, int port) {
	App *app = (App *)malloc(sizeof(App));
	if (!app) {
		return NULL;
	}

	app->_server = createServer(addr, port);

	return app;
}

void setAppState(App *app, void *state) {
	if (!app || !state) {
		fprintf(stderr, "ERROR(App): app or state are empty.\n");
		return;
	}

	app->_app_state = state;
}

void setAppRouter(App *app, Router *router) {
	if (!app || !router) {
		fprintf(stderr, "ERROR(App): app or state are empty.\n");
		return;
	}

	setRouter(app->_server, router);
}

void freeApp(App *app) {
	if (!app) {
		fprintf(stderr, "ERROR(App): app is null.\n");
	}

	freeServer(app->_server);
	free(app);
}

void serveApp(App *app) {
	if (!app) {
		fprintf(stderr, "ERROR(App): app is null.\n");
	}

	serve(app->_server);
}
