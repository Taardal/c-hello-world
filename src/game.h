#ifndef GAME_H
#define GAME_H

#include "dispatcher.h"
#include "game_loop.h"
#include "keyboard.h"
#include "numbers.h"
#include "renderer.h"
#include "scene.h"
#include "window.h"

typedef struct {
    Dispatcher dispatcher;
    GameLoop game_loop;
    Keyboard keyboard;
    Renderer renderer;
    Scene scene;
    Window window;
} Game;

typedef struct {
    const char* name;
    i32 window_width;
    i32 window_height;
    bool window_vsync;
    const char* vertex_shader_path;
    const char* fragment_shader_path;
} GameConfig;

/**
 * @brief Create a game.
 *
 * @param[out] game The game to create.
 * @param[in] config The config for creating the game.
 *
 * @return True if the game was created successfully.
 */
bool create_game(Game* game, GameConfig* config); 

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
