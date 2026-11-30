#include "scene.h"
#include "keyboard.h"
#include "numbers.h"
#include "renderer.h"
#include "time.h"

#include <GLFW/glfw3.h>

#include <assert.h>
#include <math.h>
#include <stdio.h>

bool create_scene(Scene* scene, SceneConfig* config) {
    assert(scene);

    assert(config);
    assert(config->window);
    assert(config->renderer);

    scene->window = config->window;
    scene->renderer = config->renderer;
    scene->keyboard = config->keyboard;

    scene->player.x = 0;
    scene->player.y = 0;
    scene->player.width = 16;
    scene->player.height = 16;
    scene->player.color = 0xFFFF00FF;

    return true;
}

bool update_scene(Scene* scene, f64 timestep) {
    assert(scene);

    i32 direction_x = scene->player.direction_x;
    i32 direction_y = scene->player.direction_y;

    if (is_key_pressed(scene->keyboard, GLFW_KEY_UP)) {
        direction_y = -1;
    }
    if (is_key_pressed(scene->keyboard, GLFW_KEY_DOWN)) {
        direction_y = 1;
    }
    if (is_key_pressed(scene->keyboard, GLFW_KEY_LEFT)) {
        direction_x = -1;
    }
    if (is_key_pressed(scene->keyboard, GLFW_KEY_RIGHT)) {
        direction_x = 1;
    }

    constexpr i32 movement_speed = 60;
    bool moved = direction_x != 0 || direction_y != 0;
    if (moved) {
        f64 distance = movement_speed * (f32) timestep;
        scene->player.x += distance * direction_x;
        scene->player.y += distance * direction_y;
        printf("%fx, %fy\n", scene->player.x, scene->player.y);
    }

    return true;
}

bool render_scene(Scene* scene) {
    assert(scene);

    Quad quad = {};
    quad.x = (i32) floorf(scene->player.x);
    quad.y = (i32) floorf(scene->player.y);
    quad.width = scene->player.width;
    quad.height = scene->player.height;
    quad.color = scene->player.color;

    submit_quad(scene->renderer, &quad);
    return true;
}
