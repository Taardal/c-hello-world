#ifndef GAME_H
#define GAME_H

#include "metrics.h"
#include "renderer.h"
#include "window.h"

typedef struct {
    bool running;
    GameLoopMetrics metrics;
    GameLoopTimeline timeline;
    Renderer renderer;
    Window window;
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
