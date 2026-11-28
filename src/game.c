#include "game.h"
#include "renderer.h"
#include <assert.h>
#include <stdio.h>

static void on_window_close(void* user_data);
static bool update(Game* game);
static bool render(Game* game);

bool run_game(Game* game) {
    assert(game);

    // -------------------------------------
    // Initialization
    // -------------------------------------

    Window window = {};
    window.name = game->name;
    window.width = game->width;
    window.height = game->height;
    window.user_data = game;
    window.on_close = &on_window_close;

    if (!create_window(&window)) {
        fprintf(stderr, "Could not create window\n");
        return false;
    }
    game->window = &window;

    Renderer renderer = {};
    renderer.vertex_shader_path = game->vertex_shader_path;
    renderer.fragment_shader_path = game->fragment_shader_path;

    if (!create_renderer(&renderer)) {
        fprintf(stderr, "Could not create window\n");
        return false;
    }
    game->renderer = &renderer;

    // -------------------------------------
    // Runtime
    // -------------------------------------

    bool runtime_error = false;

    game->running = true;
    while (game->running) {
        bool updated = update(game);
        if (!updated) {
            game->running = false;
            runtime_error = true;
            fprintf(stderr, "Could not update game\n");
            break;
        }
        bool rendered = render(game);
        if (!rendered) {
            game->running = false;
            runtime_error = true;
            fprintf(stderr, "Could not render game\n");
            break;
        }
    }

    // -------------------------------------
    // Termination
    // -------------------------------------

    destroy_renderer(game->renderer);
    destroy_window(game->window);

    return !runtime_error;
}

static void on_window_close(void* user_data) {
    assert(user_data);
    auto game = (Game*) user_data;
    game->running = false;
}

static bool update(Game* game) {
    assert(game);
    update_window(game->window);
    return true;
}

static bool render(Game* game) {
    assert(game);
    render_frame(game->renderer);
    return true;
}
