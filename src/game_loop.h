#ifndef GAME_LOOP_H
#define GAME_LOOP_H

#include "metrics.h"
#include "numbers.h"
#include "renderer.h"
#include "time.h"
#include "window.h"

typedef struct {
    Window* window;
    Renderer* renderer;
    bool running;
    void* user_data;
    bool (*on_events)(void* user_data);
    bool (*on_update)(void* user_data, f64 timestep);
    bool (*on_render)(void* user_data);
    GameLoopMetrics metrics;
    GameLoopTimeline timeline;
    i64 game_clock_lag_ns;
    Time last_cycle_start_time;
} GameLoop;

typedef struct {
    Window* window;
    Renderer* renderer;
    void* user_data;
    bool (*on_events)(void* user_data);
    bool (*on_update)(void* user_data, f64 timestep);
    bool (*on_render)(void* user_data);
} GameLoopConfig;

/**
 * @brief Create a game loop.
 *
 * @param[out] game The game loop to create.
 * @param[in] config The config for creating the game loop.
 *
 * @return True if the game loop was created successfully.
 */
bool create_game_loop(GameLoop* game_loop, GameLoopConfig* config);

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
