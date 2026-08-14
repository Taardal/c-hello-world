#include "game.h"
#include "window.h"

#include <GLFW/glfw3.h>
#include <stdio.h>

void on_window_close(void* user_data) {
    auto game = (Game*) user_data;
    game->running = false;
}

i32 run(Game* game) {
    WindowConfig window_config = {};
    window_config.name = game->name;
    window_config.width = game->width;
    window_config.height = game->height;
    window_config.user_data = game;
    window_config.on_close = &on_window_close;

    GLFWwindow* window = create_window(&window_config);
    if (!window) {
        return 1;
    }

    game->running = true;
    while (game->running) {
        update_window(window);
    }

    destroy_window(window);
    return 0;
}
