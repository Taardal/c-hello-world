#include "game_loop.h"
#include "metrics.h"
#include "numbers.h"
#include "renderer.h"
#include "time.h"
#include "window.h"

#include <assert.h>
#include <stdio.h>


// Update at fixed timesteps to have game systems update at a predictable rate.
static constexpr f64 TIMESTEP_SEC = 1.0 / 60.0;
static constexpr i64 TIMESTEP_NS = NS_PER_SEC / 60;
static constexpr i64 MAX_TIMESTEP_NS = NS_PER_SEC;

static bool tick_game_loop(GameLoop* game_loop);

bool create_game_loop(GameLoop* game_loop, GameLoopConfig* config) {
    assert(game_loop);

    assert(config);
    assert(config->window);
    assert(config->renderer);

    game_loop->window = config->window;
    game_loop->renderer = config->renderer;
    game_loop->user_data = config->user_data;
    game_loop->on_update = config->on_update;
    game_loop->on_render = config->on_render;

    return true;
}

bool run_game_loop(GameLoop* game_loop) {
    assert(game_loop);

    // How far the game clock is behind the app clock.
    // Start the game clock one step behind the app clock to trigger an update 
    // on the first cycle instead of waiting for it to build up.
    game_loop->game_clock_lag_ns = TIMESTEP_NS;

    // The duration of the previous cycle to tick the game clock forwards.
    game_loop->last_cycle_start_time = time_now();

    game_loop->running = true;
    bool error = false;

    while (game_loop->running) {
        if (!tick_game_loop(game_loop)) {
            error = true;
            fprintf(stderr, "Could not tick game loop\n");
            break;
        }
    }
    game_loop->running = false;
    return !error;
}

void stop_game_loop(GameLoop* game_loop) {
    assert(game_loop);
    game_loop->running = false;
}

static bool tick_game_loop(GameLoop* game_loop) {
    assert(game_loop);

    //
    // BEGIN CYCLE
    //

    Time cycle_start_time = time_now();
    game_loop->timeline.cycle_begin_time = cycle_start_time;

    i64 last_cycle_duration_ns = time_ns(&cycle_start_time) - time_ns(&game_loop->last_cycle_start_time);

    // If the last cycle lasted too long, assume that we have resumed from a breakpoint or similar
    // and override the duration to the target timestep to avoid big spikes in game systems.
    if (last_cycle_duration_ns > MAX_TIMESTEP_NS) {
        last_cycle_duration_ns = TIMESTEP_NS;
    }

    game_loop->last_cycle_start_time = cycle_start_time;
    game_loop->game_clock_lag_ns += last_cycle_duration_ns;

    //
    // PROCESS EVENTS
    //

    poll_window_events();
    game_loop->timeline.events_complete_time = time_now();

    //
    // UPDATE
    //

    i64 update_start_lag_ns = game_loop->game_clock_lag_ns;
    u32 update_count = 0;

    // Update game clock at fixed timesteps to have game systems update at a predictable rate.
    // Whenever the game clock lags behind the app clock by one-or-more timesteps, tick the game
    // clock forwards until it's caught up.
    while (game_loop->game_clock_lag_ns >= TIMESTEP_NS) {
        if (game_loop->on_update) {
            if (!game_loop->on_update(game_loop->user_data, TIMESTEP_SEC)) {
                fprintf(stderr, "Could not update game loop\n");
                return false;
            }
        }
        game_loop->game_clock_lag_ns -= TIMESTEP_NS;
        update_count++;
    }

    i64 update_end_lag_ns = game_loop->game_clock_lag_ns;
    game_loop->timeline.update_complete_time = time_now();

    //
    // RENDER
    //

    clear_frame(game_loop->renderer);
    if (game_loop->on_render) {
        if (!game_loop->on_render(game_loop->user_data)) {
            fprintf(stderr, "Could not render game loop\n");
            return false;
        }
    }
    render_frame(game_loop->renderer);
    swap_window_buffers(game_loop->window);
    game_loop->timeline.render_complete_time = time_now();

    //
    // END CYCLE
    //

    game_loop->timeline.cycle_end_time = time_now();

    set_metrics_timeline(&game_loop->metrics, &game_loop->timeline);

    if (update_count > 0) {
        game_loop->metrics.update_timestep_ns = update_start_lag_ns - update_end_lag_ns;
        game_loop->metrics.updates_per_second = update_count / (game_loop->metrics.update_timestep_ns / NS_PER_SEC);
    }
    if (game_loop->metrics.render_duration_ns > 0) {
        game_loop->metrics.frames_per_second = 1.0 / ((f64) game_loop->metrics.cycle_duration_ns / NS_PER_SEC);
    }

    return true;
}
