#include "game.h"
#include "dispatcher.h"
#include "game_loop.h"
#include "keyboard.h"
#include "numbers.h"
#include "renderer.h"
#include "scene.h"
#include "window.h"
#include "window_events.h"

#include <GLFW/glfw3.h>

#include <assert.h>
#include <stdio.h>

static bool on_update(void* user_data, f64 timestep);
static bool on_render(void* user_data);
static void on_event(void* user_data, u32 group, u32 type, void* event);

bool create_game(Game* game, GameConfig* config) {
    assert(game);
    assert(config);

    if (!create_dispatcher(&game->dispatcher)) {
        fprintf(stderr, "Could not create dispatcher\n");
        return false;
    }

    void* dispatch_user_data = game;
    if (!subscribe_to_dispatches(&game->dispatcher, dispatch_user_data, &on_event)) {
        fprintf(stderr, "Could not subscribe to dispatches\n");
        return false;
    }

    WindowConfig window_config = {};
    window_config.title = config->name;
    window_config.width = config->window_width;
    window_config.height = config->window_height;
    window_config.vsync = config->window_vsync;
    window_config.dispatcher = &game->dispatcher;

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
    
    GameLoopConfig game_loop_config = {};
    game_loop_config.window = &game->window;
    game_loop_config.renderer = &game->renderer;
    game_loop_config.user_data = game;
    game_loop_config.on_update = &on_update;
    game_loop_config.on_render = &on_render;

    if (!create_game_loop(&game->game_loop, &game_loop_config)) {
        fprintf(stderr, "Could not create game loop\n");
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

static bool on_update(void* user_data, f64 timestep) {
    assert(user_data);
    Game* game = user_data;

    if (!update_scene(&game->scene, timestep)) {
        fprintf(stderr, "Could not update scene\n");
        return false;
    }

    static char window_title[64];
    static f64 window_title_update_delta = 0; 
    constexpr f64 window_title_update_interval_sec = 1.0; 
    window_title_update_delta += timestep;
    if (window_title_update_delta >= window_title_update_interval_sec) {
        snprintf(
            window_title, 
            sizeof(window_title), 
            "%s - %.1f UPS, %.1f FPS\n", 
            game->window.title, 
            game->game_loop.metrics.updates_per_second, 
            game->game_loop.metrics.frames_per_second
        );
        glfwSetWindowTitle(game->window.glfw_window, window_title);
        window_title_update_delta -= window_title_update_interval_sec;
    }

    return true;
}

static bool on_render(void* user_data) {
    assert(user_data);
    Game* game = user_data;

    if (!render_scene(&game->scene)) {
        fprintf(stderr, "Could not render scene\n");
        return false;
    }

    return true;
}

static void on_event(void* user_data, u32 group, u32 type, void* event) {
    assert(user_data);
    assert(group);
    assert(type);
    // The `event` parameter may be nullptr because not all events have a payload.

    Game* game = user_data;

    if (group == WINDOW_EVENT_GROUP) {
        if (type == WINDOW_EVENT_TYPE_CLOSE) {
            stop_game_loop(&game->game_loop);
        } else if (type == WINDOW_EVENT_TYPE_KEY) {
            assert(event);
            WindowKeyEvent* key_event = event;
            bool key_pressed = key_event->action == GLFW_PRESS;
            if (key_pressed && key_event->key == GLFW_KEY_ESCAPE) {
                stop_game_loop(&game->game_loop);
            }
        }
    }
}
