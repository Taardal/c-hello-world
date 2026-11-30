#include "window.h"
#include "GLFW/glfw3.h"
#include "numbers.h"
#include "opengl.h"
#include <assert.h>
#include <stdio.h>
#include <string.h>

static void on_glfw_error(i32 error, const char* description);
static void on_window_close(GLFWwindow* window);
static void on_key_change(GLFWwindow* window, i32 key, i32 scan_code, i32 action, i32 mods);

bool create_window(Window* window) { 
    assert(window);
    assert(window->width > 0);
    assert(window->height > 0);
    assert(strlen(window->name) > 0);

    if (!glfwInit()) {
        fprintf(stderr, "Could not initialize GLFW\n");
        return false;
    }
    printf("Initialized GLFW\n");

    glfwWindowHint(GLFW_CONTEXT_VERSION_MAJOR, 4);
    glfwWindowHint(GLFW_CONTEXT_VERSION_MINOR, 1);
    glfwWindowHint(GLFW_OPENGL_PROFILE, GLFW_OPENGL_CORE_PROFILE);
    glfwWindowHint(GLFW_OPENGL_FORWARD_COMPAT, GL_TRUE); // Required on macOS

    glfwSetErrorCallback(on_glfw_error);

    GLFWmonitor* fullscreen_monitor = nullptr;
    GLFWwindow* shared_window = nullptr;
    GLFWwindow* glfw_window = glfwCreateWindow(
            window->width, 
            window->height, 
            window->name, 
            fullscreen_monitor, 
            shared_window
    );
    if (!glfw_window) {
        fprintf(stderr, "Could not create GLFW window\n");
        return false;
    }
    printf("Created GLFW window\n");
    window->glfw_window = glfw_window;

    glfwSetWindowUserPointer(glfw_window, window);
    glfwSetWindowCloseCallback(glfw_window, on_window_close);
    glfwSetKeyCallback(glfw_window, on_key_change);

    glfwMakeContextCurrent(glfw_window);

    glfwSwapInterval(0); // Disable VSync

    if (!gladLoadGL(glfwGetProcAddress)) {
        fprintf(stderr, "Could not load GLAD\n");
        return false;
    }

    gl_print_context();
    return true;
}

void destroy_window(Window* window) {
    if (!window || !window->glfw_window) {
        return;
    }

    glfwDestroyWindow(window->glfw_window);
    printf("Destroyed GLFW window\n");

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

static void on_glfw_error(i32 error, const char* description) {
    printf("GLFW Error -- %d: %s", error, description);
}

static void on_window_close(GLFWwindow* glfw_window) {
    auto window = (Window*) glfwGetWindowUserPointer(glfw_window);
    assert(window);
    window->on_close(window->user_data);
}

static void on_key_change(GLFWwindow* window, i32 key, i32 scan_code, i32 action, i32 mods) {
    // printf("key=%d, scan_code=%d, action=%d, mods=%d\n", key, scan_code, action, mods);
}
