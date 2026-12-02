#include "keyboard.h"
#include "numbers.h"

#include <GLFW/glfw3.h>

#include <assert.h>

bool create_keyboard(Keyboard* keyboard, KeyboardConfig* config) {
    assert(keyboard);
    assert(config);

    keyboard->window = config->window;

    return true;
}

bool is_key_pressed(Keyboard* keyboard, i32 key) {
    assert(keyboard);
    assert(keyboard->window);
    assert(keyboard->window->glfw_window);

    return glfwGetKey(keyboard->window->glfw_window, key) == GLFW_PRESS;
}
