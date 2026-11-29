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
 * @param[out] window The window to create.
 */
bool create_window(Window* window); 

/**
 * @brief Destroy a window.
 *
 * @param[out] window The window to destroy.
 */
void destroy_window(Window* window);

/**
 * @brief Process window events.
 *
 * Processes all pending window and input events, and returns immediately.
 */
void poll_window_events();

/**
 * @brief Set the window title.
 *
 * @param[out] window The window to set the title on.
 * @param[in] title The title to set on the window.
 */
void set_window_title(Window* window, const char* title);

/**
 * @brief Swap the window buffers.
 *
 * Swaps the front and back rendering buffers to display a new frame on the screen.
 *
 * @param[out] window The window to set the title on.
 */
void swap_window_buffers(Window* window);

#endif
