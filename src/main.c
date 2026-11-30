#include <assert.h>
#include <stdio.h>
#include <stdlib.h>

#include <glad/gl.h>
#include <GLFW/glfw3.h>

#include "game.h"
#include "numbers.h"

#ifndef RES_DIR
    #error "RES_DIR is required"
#endif

int main(int argc, char* argv[]) {
    GameConfig game_config = {};
    game_config.name = "Hello C";
    game_config.window_width = 1280;
    game_config.window_height = 760;
    game_config.window_vsync = false;
    game_config.vertex_shader_path = RES_DIR "/shader.vert";
    game_config.fragment_shader_path = RES_DIR "/shader.frag";

    Game game = {};
    if (!create_game(&game, &game_config)) {
        fprintf(stderr, "Could not create game\n");
        return EXIT_FAILURE;
    }

    i32 exit_code = EXIT_SUCCESS;
    if (!run_game(&game)) {
        fprintf(stderr, "Could not run game\n");
        exit_code = EXIT_FAILURE;
    }

    destroy_game(&game);
    return exit_code;
}
