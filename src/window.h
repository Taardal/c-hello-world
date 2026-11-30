#ifndef WINDOW_H
#define WINDOW_H

#include "numbers.h"

#include <glad/gl.h>
#include <GLFW/glfw3.h>

typedef struct {
    i32 key;
    i32 scan_code;
    i32 action;
    i32 mods;
} KeyEvent;

typedef struct {
    const char* title;
    void* user_data;
    void (*on_close)(void* user_data);
    void (*on_key_change)(void* user_data, KeyEvent* event);
    GLFWwindow* glfw_window;
} Window;

typedef struct {
    const char* title;
    i32 width;
    i32 height;
    bool vsync;
    void* user_data;
    void (*on_close)(void* user_data);
    void (*on_key_change)(void* user_data, KeyEvent* event);
} WindowConfig;

/**
 * @brief Create a window.
 *
 * @param[out] window The window to create.
 * @param[in] config The config for creating the window.
 *
 * @return True if the window was created successfully.
 */
bool create_window(Window* window, WindowConfig* config); 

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
