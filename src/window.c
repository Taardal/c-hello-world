#include "window.h"

void on_glfw_error(i32 error, const char* description) {
    printf("GLFW Error -- %d: %s", error, description);
}

void on_window_close_change(GLFWwindow* window) {
    auto config = (WindowConfig*) glfwGetWindowUserPointer(window);
    config->on_close(config->user_data);
}

GLFWwindow* create_window(WindowConfig* config) { 
    glfwInit();
    printf("Initialized GLFW\n");

    glfwSetErrorCallback(on_glfw_error);

    GLFWmonitor* fullscreen_monitor = nullptr;
    GLFWwindow* shared_window = nullptr;
    GLFWwindow* window = glfwCreateWindow(config->width, config->height, config->name, fullscreen_monitor, shared_window);
    if (!window) {
        return nullptr;
    }
    printf("Created GLFW window\n");

    glfwSetWindowUserPointer(window, config);
    glfwSetWindowCloseCallback(window, on_window_close_change);

    return window;
}

void destroy_window(GLFWwindow* window) {
    glfwDestroyWindow(window);
    printf("Destroyed GLFW window\n");

    glfwTerminate();
    printf("Terminated GLFW\n");
}

void update_window(GLFWwindow* window) {
    glfwPollEvents();
    glfwSwapBuffers(window);
}
