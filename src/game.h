#ifndef GAME_H
#define GAME_H

#include "numbers.h"

typedef struct {
    const char* name;
    i32 width;
    i32 height;
    bool running;
} Game;

i32 run(Game* game);

#endif
