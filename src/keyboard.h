#ifndef KEYBOARD_H
#define KEYBOARD_H

#include "numbers.h"
#include "window.h"

#include <GLFW/glfw3.h>

typedef struct {
    Window* window;
    bool pressed[GLFW_KEY_LAST];
    bool repeated[GLFW_KEY_LAST];
} Keyboard;

typedef struct {
    Window* window;
} KeyboardConfig;

bool create_keyboard(Keyboard* keyboard, KeyboardConfig* config);

void process_key_event(Keyboard* keyboard, KeyEvent* event);

bool is_key_pressed(Keyboard* keyboard, i32 key);

#endif
