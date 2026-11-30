#include "window.h"
#include "numbers.h"
#include "opengl.h"

#include <GLFW/glfw3.h>

#include <assert.h>
#include <stdio.h>
#include <string.h>

static void on_error(i32 error, const char* description);
static void on_window_close(GLFWwindow* glfw_window);
static void on_key_change(GLFWwindow* glfw_window, i32 key, i32 scan_code, i32 action, i32 mods);

bool create_window(Window* window, WindowConfig* config) { 
    assert(window);

    assert(config);
    assert(config->width > 0);
    assert(config->height > 0);
    assert(strlen(config->title) > 0);

    window->title = config->title;
    window->user_data = config->user_data;
    window->on_close = config->on_close;
    window->on_key_change = config->on_key_change;

    if (!glfwInit()) {
        fprintf(stderr, "Could not initialize GLFW\n");
        return false;
    }
    printf("Initialized GLFW\n");

    glfwWindowHint(GLFW_CONTEXT_VERSION_MAJOR, 4);
    glfwWindowHint(GLFW_CONTEXT_VERSION_MINOR, 1);
    glfwWindowHint(GLFW_OPENGL_PROFILE, GLFW_OPENGL_CORE_PROFILE);
    glfwWindowHint(GLFW_OPENGL_FORWARD_COMPAT, GL_TRUE); // Required on macOS

    glfwSetErrorCallback(on_error);

    GLFWmonitor* fullscreen_monitor = nullptr;
    GLFWwindow* shared_window = nullptr;
    GLFWwindow* glfw_window = glfwCreateWindow(config->width, config->height, config->title, fullscreen_monitor, shared_window);
    if (!glfw_window) {
        fprintf(stderr, "Could not create GLFW window\n");
        return false;
    }
    window->glfw_window = glfw_window;
    printf("Created GLFW window\n");

    glfwSetWindowUserPointer(glfw_window, window);
    if (config->on_close) {
        glfwSetWindowCloseCallback(glfw_window, on_window_close);
    }
    if (config->on_key_change) {
        glfwSetKeyCallback(glfw_window, on_key_change);
    }

    glfwMakeContextCurrent(glfw_window);
    glfwSwapInterval(config->vsync);

    if (!gladLoadGL(glfwGetProcAddress)) {
        fprintf(stderr, "Could not load GLAD\n");
        return false;
    }

    gl_print_context();
    return true;
}

void destroy_window(Window* window) {
    if (!window) {
        return;
    }

    if (window->glfw_window) {
        glfwDestroyWindow(window->glfw_window);
        printf("Destroyed GLFW window\n");
    }

    glfwTerminate();
    printf("Terminated GLFW\n");
}

void poll_window_events() {
    glfwPollEvents();
}

void set_window_title(Window* window, const char* title) {
    assert(window);
    assert(window->glfw_window);
    assert(title);
    glfwSetWindowTitle(window->glfw_window, title);
}

void swap_window_buffers(Window* window) {
    assert(window);
    assert(window->glfw_window);
    glfwSwapBuffers(window->glfw_window);
}

static void on_error(i32 error, const char* description) {
    printf("[GLFW Error] %d: %s\n", error, description);
}

static void on_window_close(GLFWwindow* glfw_window) {
    auto window = (Window*) glfwGetWindowUserPointer(glfw_window);

    assert(window);
    assert(window->on_close);

    window->on_close(window->user_data);
}

static void on_key_change(GLFWwindow* glfw_window, i32 key, i32 scan_code, i32 action, i32 mods) {
    auto window = (Window*) glfwGetWindowUserPointer(glfw_window);

    assert(window);
    assert(window->on_key_change);

    KeyEvent event = {};
    event.key = key;
    event.scan_code = scan_code;
    event.action = action;
    event.mods = mods;

    window->on_key_change(window->user_data, &event);
}
