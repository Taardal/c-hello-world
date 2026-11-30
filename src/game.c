#include "game.h"
#include "game_loop.h"
#include "keyboard.h"
#include "numbers.h"
#include "renderer.h"
#include "time.h"
#include "window.h"
#include "scene.h"

#include <GLFW/glfw3.h>

#include <assert.h>
#include <stdio.h>

static bool on_events(void* user_data);
static bool on_update(void* user_data, f64 timestep);
static bool on_render(void* user_data);
static void on_close(void* user_data);
static void on_key_event(void* user_data, KeyEvent* event);

bool create_game(Game* game, GameConfig* config) {
    assert(game);
    assert(config);

    WindowConfig window_config = {};
    window_config.title = config->name;
    window_config.width = config->window_width;
    window_config.height = config->window_height;
    window_config.vsync = config->window_vsync;
    window_config.user_data = game;
    window_config.on_close = &on_close;
    window_config.on_key_change = &on_key_event;

    if (!create_window(&game->window, &window_config)) {
        fprintf(stderr, "Could not create window\n");
        return false;
    }

    RendererConfig renderer_config = {};
    renderer_config.vertex_shader_path = config->vertex_shader_path;
    renderer_config.fragment_shader_path = config->fragment_shader_path;

    if (!create_renderer(&game->renderer, &renderer_config)) {
        fprintf(stderr, "Could not create renderer\n");
        return false;
    }
    
    KeyboardConfig keyboard_config = {};
    keyboard_config.window = &game->window;

    if (!create_keyboard(&game->keyboard, &keyboard_config)) {
        fprintf(stderr, "Could not create keyboard\n");
        return false;
    }

    SceneConfig scene_config = {};
    scene_config.window = &game->window;
    scene_config.renderer = &game->renderer;
    scene_config.keyboard = &game->keyboard;

    if (!create_scene(&game->scene, &scene_config)) {
        fprintf(stderr, "Could not create scene\n");
        return false;
    }

    GameLoopConfig game_loop_config = {};
    game_loop_config.user_data = game;
    game_loop_config.on_events = &on_events;
    game_loop_config.on_update = &on_update;
    game_loop_config.on_render = &on_render;

    if (!create_game_loop(&game->game_loop, &game_loop_config)) {
        fprintf(stderr, "Could not create game loop\n");
        return false;
    }

    return true;
}

void destroy_game(Game* game) {
    if (!game) {
        return;
    }
    destroy_renderer(&game->renderer);
    destroy_window(&game->window);
}

bool run_game(Game* game) {
    assert(game);

    if (!run_game_loop(&game->game_loop)) {
        fprintf(stderr, "Could not run game loop\n");
        return false;
    }

    return true;
}

static bool on_events(void* user_data) {
    poll_window_events();
    return true;
}

static bool on_update(void* user_data, f64 timestep) {
    assert(user_data);
    Game* game = user_data;

    if (is_key_pressed(&game->keyboard, GLFW_KEY_ESCAPE)) {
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
            game->window.title, 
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

static void on_key_event(void* user_data, KeyEvent* event) {
    assert(user_data);
    assert(event);
    Game* game = user_data;
    process_key_event(&game->keyboard, event);
}
