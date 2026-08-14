#ifndef WINDOW_H
#define WINDOW_H

#include "numbers.h"

#include <GLFW/glfw3.h>

typedef struct {
    const char* name;
    i32 width;
    i32 height;
    void* user_data;
    void (*on_close)(void*);
} WindowConfig;

void on_glfw_error(i32 error, const char* description);

void on_window_close_change(GLFWwindow* window); 

GLFWwindow* create_window(WindowConfig* config); 

void destroy_window(GLFWwindow* window);

void update_window(GLFWwindow* window); 

#endif
