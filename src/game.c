#include "game.h"
#include "game_loop.h"
#include "input.h"
#include "numbers.h"
#include "renderer.h"
#include "time.h"
#include "window.h"
#include "scene.h"
#include <GLFW/glfw3.h>
#include <assert.h>
#include <stdio.h>
#include <time.h>

static bool on_events(void* user_data);
static bool on_update(void* user_data, f64 timestep);
static bool on_render(void* user_data);
static void on_close(void* user_data);

bool run_game(Game* game) {
    assert(game);

    game->window.user_data = game;
    game->window.on_close = &on_close;

    if (!create_window(&game->window)) {
        fprintf(stderr, "Could not create window\n");
        return false;
    }

    if (!create_renderer(&game->renderer)) {
        fprintf(stderr, "Could not create renderer\n");
        return false;
    }

    game->scene.window = &game->window;
    game->scene.renderer = &game->renderer;

    if (!create_scene(&game->scene)) {
        fprintf(stderr, "Could not create scene\n");
        return false;
    }

    game->game_loop.user_data = game;
    game->game_loop.on_events = &on_events;
    game->game_loop.on_update = &on_update;
    game->game_loop.on_render = &on_render;

    bool runtime_error = false;
    if (!run_game_loop(&game->game_loop)) {
        fprintf(stderr, "Could not run game loop\n");
        runtime_error = true;
    }

    destroy_renderer(&game->renderer);
    destroy_window(&game->window);

    return !runtime_error;
}

static bool on_events(void* user_data) {
    poll_window_events();
    return true;
}

static bool on_update(void* user_data, f64 timestep) {
    assert(user_data);
    Game* game = user_data;

    if (is_key_pressed(&game->window, GLFW_KEY_ESCAPE)) {
        on_close(game);
        return true;
    }

    if (!update_scene(&game->scene, timestep)) {
        fprintf(stderr, "Could not update scene\n");
        return false;
    }

    return true;
}

static bool on_render(void* user_data) {
    assert(user_data);
    Game* game = user_data;

    clear_frame(&game->renderer);
    if (!render_scene(&game->scene)) {
        fprintf(stderr, "Could not render scene\n");
        return false;
    }
    render_frame(&game->renderer);
    swap_window_buffers(&game->window);

    static char window_title[64];
    static i64 window_title_update_delta = 0; 
    window_title_update_delta += game->game_loop.metrics.cycle_duration_ns;
    if (window_title_update_delta >= NS_PER_SEC) {
        snprintf(
            window_title, 
            sizeof(window_title), 
            "%s - %.1f UPS, %.1f FPS\n", 
            game->window.name, 
            game->game_loop.metrics.updates_per_second, 
            game->game_loop.metrics.frames_per_second
        );
        glfwSetWindowTitle(game->window.glfw_window, window_title);
        window_title_update_delta -= NS_PER_SEC;
    }

    return true;
}

static void on_close(void* user_data) {
    assert(user_data);
    Game* game = user_data;
    stop_game_loop(&game->game_loop);
}

