#include "input.h"
#include "numbers.h"
#include "window.h"
#include <GLFW/glfw3.h>
#include <assert.h>
#include <stdio.h>

bool is_key_pressed(Window* window, i32 key) {
    assert(window);
    assert(window->glfw_window);
    return glfwGetKey(window->glfw_window, key) == GLFW_PRESS;
}
