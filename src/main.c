#include "game.h"

#include <GLFW/glfw3.h>
#include <stdio.h>

int main(int argc, char* argv[]) {
    printf("Hello World\n");

    Game game = {};
    game.name = "Hello C";
    game.width = 1280;
    game.height = 760;

    i32 result = run(&game);
    if (result != 0) {
        printf("Fatal error: %d\n", result);
        return result;
    }
    return 0;
}
