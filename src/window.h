#ifndef WINDOW_H
#define WINDOW_H

#include "numbers.h"

#include <glad/gl.h>
#include <GLFW/glfw3.h>

typedef struct {
    const char* name;
    i32 width;
    i32 height;
    void* user_data;
    void (*on_close)(void*);
    GLFWwindow* glfw_window;
} Window;

/**
 * @brief Create a window.
 *
 * @param window The window to create.
 */
bool create_window(Window* window); 

/**
 * @brief Destroy a window.
 *
 * @param window The window to destroy.
 */
void destroy_window(Window* window);

/**
 * @brief Update a window. 
 *
 * @param window The window to update.
 */
void update_window(Window* window); 

#endif
