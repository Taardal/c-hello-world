#ifndef GAME_LOOP_H
#define GAME_LOOP_H

#include "metrics.h"
#include "numbers.h"

typedef struct {
    bool running;
    GameLoopMetrics metrics;
    GameLoopTimeline timeline;
    void* user_data;
    bool (*on_events)(void*);
    bool (*on_update)(void*, f64 timestep);
    bool (*on_render)(void*);
} GameLoop;

/**
 * @brief Run a game loop.
 *
 * Runs blocking until stopped.
 *
 * @param[out] game_loop The game loop to run.
 */
bool run_game_loop(GameLoop* game_loop);

/**
 * @brief Stop a game loop.
 *
 * @param[out] game_loop The game loop to stop.
 */
void stop_game_loop(GameLoop* game_loop);

#endif
