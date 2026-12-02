#ifndef WINDOW_EVENTS_H
#define WINDOW_EVENTS_H

#include "numbers.h"

static constexpr u32 WINDOW_EVENT_GROUP = 0x2E449AD9;

typedef enum : u32 {
    WINDOW_EVENT_TYPE_NONE = 0,
    WINDOW_EVENT_TYPE_CLOSE = 1,
    WINDOW_EVENT_TYPE_KEY = 2,
} WindowEventType;

typedef struct {
    i32 key;
    i32 scan_code;
    i32 action;
    i32 mods;
} WindowKeyEvent;

#endif
