#pragma once
#include "router/router.h"


typedef struct App App;


App *createApp(char *addr, int port);

void freeApp(App *app);

void setAppState(App *app, void *state);

void setAppRouter(App *app, Router *router);

void serveApp(App *app);
