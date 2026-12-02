#ifndef KEYBOARD_H
#define KEYBOARD_H

#include "numbers.h"
#include "window.h"

typedef struct {
    Window* window;
} Keyboard;

typedef struct {
    Window* window;
} KeyboardConfig;

bool create_keyboard(Keyboard* keyboard, KeyboardConfig* config);

bool is_key_pressed(Keyboard* keyboard, i32 key);

#endif
