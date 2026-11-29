#include <assert.h>
#include <glad/gl.h>
#include <GLFW/glfw3.h>
#include <stdio.h>

#include "game.h"

#ifndef RES_DIR
    #error "RES_DIR is required"
#endif

int main(int argc, char* argv[]) {
    Game game = {};
    game.window.name = "Hello C";
    game.window.width = 1280;
    game.window.height = 760;
    game.renderer.vertex_shader_path = RES_DIR "/shader.vert";
    game.renderer.fragment_shader_path = RES_DIR "/shader.frag";

    if (!run_game(&game)) {
        fprintf(stderr, "Could not run game\n");
        return 1;
    }
    return 0;
}
