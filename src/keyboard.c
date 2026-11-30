#include "keyboard.h"
#include "numbers.h"
#include "window.h"

#include <GLFW/glfw3.h>

#include <assert.h>
#include <stdio.h>

bool create_keyboard(Keyboard* keyboard, KeyboardConfig* config) {
    assert(keyboard);
    assert(config);

    keyboard->window = config->window;

    return true;
}

void process_key_event(Keyboard* keyboard, KeyEvent* event) {
    assert(keyboard);
    assert(event);

    if (event->action == 0) {
        keyboard->pressed[event->key] = false;
        keyboard->repeated[event->key] = false;
    } else if (event->action == 1) {
        keyboard->pressed[event->key] = true;
    } else if (event->action == 2) {
        keyboard->repeated[event->key] = true;
    }
}

bool is_key_pressed(Keyboard* keyboard, i32 key) {
    assert(keyboard);

    if (key < 0) {
        return false;
    }
    if (key > GLFW_KEY_LAST) {
        return false;
    }
    return keyboard->pressed[key];
}

bool is_key_repeated(Keyboard* keyboard, i32 key) {
    assert(keyboard);

    if (key < 0) {
        return false;
    }
    if (key > GLFW_KEY_LAST) {
        return false;
    }
    return keyboard->repeated[key];
}
