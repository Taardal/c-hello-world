#ifndef GAME_H
#define GAME_H

#include "numbers.h"
#include "renderer.h"
#include "window.h"

typedef struct {
    const char* name;
    i32 width;
    i32 height;
    bool running;
    const char* vertex_shader_path;
    const char* fragment_shader_path;
    Renderer* renderer;
    Window* window;
} Game;

/**
 * @brief Create a game.
 *
 * @param game The game to create.
 *
 * @return True if the game was created successfully.
 */
bool create_game(Game* game); 

/**
 * @brief Destroy a game.
 *
 * @param game The game to destroy.
 */
void destroy_game(Game* game);

/**
 * @brief Run a game.
 *
 * @param game The game to run.
 *
 * @return True if the game completed successfully.
 */
bool run_game(Game* game);

#endif
