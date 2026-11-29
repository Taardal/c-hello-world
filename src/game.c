#include "game.h"
#include "GLFW/glfw3.h"
#include "input.h"
#include "numbers.h"
#include "renderer.h"
#include "time.h"
#include <assert.h>
#include <stdio.h>
#include <time.h>

static void on_window_close(void* user_data);
static bool run_game_loop(Game* game);
static bool update(Game* game, f64 timestep);
static bool render(Game* game);

bool run_game(Game* game) {
    assert(game);

    game->window.user_data = game;
    game->window.on_close = &on_window_close;

    if (!create_window(&game->window)) {
        fprintf(stderr, "Could not create window\n");
        return false;
    }

    if (!create_renderer(&game->renderer)) {
        fprintf(stderr, "Could not create window\n");
        return false;
    }

    game->running = true;

    bool runtime_error = false;
    if (!run_game_loop(game)) {
        fprintf(stderr, "Could not run game\n");
        runtime_error = true;
    }

    game->running = false;

    destroy_renderer(&game->renderer);
    destroy_window(&game->window);

    return !runtime_error;
}

static void on_window_close(void* user_data) {
    assert(user_data);
    auto game = (Game*) user_data;
    game->running = false;
}

static bool run_game_loop(Game* game) {
    bool runtime_error = false;

    constexpr i64 nanoseconds_per_second = 1'000'000'000;

    // Update game at fixed timesteps to have game systems update at a predictable rate
    constexpr f64 timestep_sec = 1.0 / 60.0;
    constexpr f64 timestep_ns = nanoseconds_per_second / 60.0;
    constexpr i64 max_timestep_ns = nanoseconds_per_second;

    // How far the game clock is behind the app clock
    // Start it at the timestep to trigger an update on the very first cycle instead of waiting for it to build up.
    i64 game_clock_lag_ns = timestep_ns;

    // Use the duration of the last game loop cycle to increment game clock lag
    Time last_cycle_start_time = time_now();

    while (game->running) {

        //
        // BEGIN CYCLE
        //

        Time cycle_start_time = time_now();
        game->timeline.cycle_begin_time = cycle_start_time;

        i64 last_cycle_duration_ns = time_ns(&cycle_start_time) - time_ns(&last_cycle_start_time);

        // If the last cycle lasted too long, assume that we have resumed from a breakpoint or similar
        // and override the duration to the target timestep to avoid big spikes in game systems.
        if (last_cycle_duration_ns > max_timestep_ns) {
            last_cycle_duration_ns = timestep_ns;
        }

        last_cycle_start_time = cycle_start_time;
        game_clock_lag_ns += last_cycle_duration_ns;

        //
        // PROCESS EVENTS
        //

        poll_window_events();
        game->timeline.events_complete_time = time_now();

        //
        // UPDATE
        //

        i64 update_start_lag_ns = game_clock_lag_ns;
        u32 update_count = 0;

        // Update game clock at fixed timesteps to have game systems update at a predictable rate.
        // Whenever the game clock lags behind the app clock by one-or-more timesteps, tick the game
        // clock forwards until it's caught up.
        while (game_clock_lag_ns >= timestep_ns) {
            if (!update(game, timestep_sec)) {
                fprintf(stderr, "Could not update game\n");
                return false;
            }
            game_clock_lag_ns -= timestep_ns;
            update_count++;
        }

        i64 update_end_lag_ns = game_clock_lag_ns;
        game->timeline.update_complete_time = time_now();

        //
        // RENDER
        //

        clear_frame(&game->renderer);
        if (!render(game)) {
            fprintf(stderr, "Could not render game\n");
            return false;
        }
        render_frame(&game->renderer);
        game->timeline.render_complete_time = time_now();

        swap_window_buffers(&game->window);

        //
        // END CYCLE
        //

        game->timeline.cycle_end_time = time_now();

        set_metrics_timeline(&game->metrics, &game->timeline);

        if (update_count > 0) {
            game->metrics.update_timestep_ns = update_start_lag_ns - update_end_lag_ns;
            game->metrics.updates_per_second = update_count / (game->metrics.update_timestep_ns / nanoseconds_per_second);
        }
        if (game->metrics.render_duration_ns > 0) {
            game->metrics.frames_per_second = 1.0 / ((f64) game->metrics.render_duration_ns / nanoseconds_per_second);
        }

        static char window_title[64];
        static i64 window_title_update_delta = 0; 
        window_title_update_delta += game->metrics.cycle_duration_ns;
        if (window_title_update_delta >= nanoseconds_per_second) {
            snprintf(
                window_title, 
                sizeof(window_title), 
                "%s - %.1f UPS, %.1f FPS\n", 
                game->window.name, 
                game->metrics.updates_per_second, 
                game->metrics.frames_per_second
            );
            glfwSetWindowTitle(game->window.glfw_window, window_title);
            window_title_update_delta -= nanoseconds_per_second;
        }
    }
    return true;
}

static Quad quad = {
    .x = 0,
    .y = 0,
    .width = 16,
    .height = 16,
    .color = 0xFFFF00FF,
};

static bool update(Game* game, f64 timestep) {
    assert(game);

    if (is_key_pressed(&game->window, GLFW_KEY_ESCAPE)) {
        game->running = false;
        return true;
    }

    i32 x_direction = 0;
    i32 y_direction = 0;

    if (is_key_pressed(&game->window, GLFW_KEY_UP)) {
        y_direction = -1;
    }
    if (is_key_pressed(&game->window, GLFW_KEY_DOWN)) {
        y_direction = 1;
    }
    if (is_key_pressed(&game->window, GLFW_KEY_LEFT)) {
        x_direction = -1;
    }
    if (is_key_pressed(&game->window, GLFW_KEY_RIGHT)) {
        x_direction = 1;
    }

    bool moved = x_direction != 0 || y_direction != 0;
    if (moved) {
        constexpr i32 movement_speed = 50;
        f64 distance = movement_speed * timestep;
        if (distance <= 1.0) {
            distance = 1.0;
        }
        quad.x += distance * x_direction;
        quad.y += distance * y_direction;
        printf("%dx, %dy\n", quad.x, quad.y);
    }

    return true;
}

static bool render(Game* game) {
    assert(game);

    render_quad(&game->renderer, &quad);

    return true;
}
