#ifndef GAME_H
#define GAME_H

#include "game_loop.h"
#include "renderer.h"
#include "window.h"
#include "scene.h"

typedef struct {
    GameLoop game_loop;
    Renderer renderer;
    Window window;
    Scene scene;
} Game;

/**
 * @brief Create a game.
 *
 * @param[out] game The game to create.
 *
 * @return True if the game was created successfully.
 */
bool create_game(Game* game); 

/**
 * @brief Destroy a game.
 *
 * @param[out] game The game to destroy.
 */
void destroy_game(Game* game);

/**
 * @brief Run a game.
 *
 * @param[out] game The game to run.
 *
 * @return True if the game completed successfully.
 */
bool run_game(Game* game);

#endif
