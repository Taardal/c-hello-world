#include "scene.h"
#include "GLFW/glfw3.h"
#include "input.h"
#include "numbers.h"
#include "renderer.h"
#include <assert.h>
#include <stdio.h>

bool create_scene(Scene* scene) {
    assert(scene);

    scene->player.x = 0;
    scene->player.y = 0;
    scene->player.width = 16;
    scene->player.height = 16;
    scene->player.color = 0xFFFF00FF;

    return true;
}

bool update_scene(Scene* scene, f64 timestep) {
    assert(scene);

    i32 x_direction = 0;
    i32 y_direction = 0;

    if (is_key_pressed(scene->window, GLFW_KEY_UP)) {
        y_direction = -1;
    }
    if (is_key_pressed(scene->window, GLFW_KEY_DOWN)) {
        y_direction = 1;
    }
    if (is_key_pressed(scene->window, GLFW_KEY_LEFT)) {
        x_direction = -1;
    }
    if (is_key_pressed(scene->window, GLFW_KEY_RIGHT)) {
        x_direction = 1;
    }

    bool moved = x_direction != 0 || y_direction != 0;
    if (moved) {
        constexpr i32 movement_speed = 10;
        f64 distance = movement_speed * timestep;
        if (distance <= 1.0) {
            distance = 1.0;
        }
        scene->player.x += distance * x_direction;
        scene->player.y += distance * y_direction;
        printf("%dx, %dy\n", scene->player.x, scene->player.y);
    }

    return true;
}

bool render_scene(Scene* scene) {
    assert(scene);

    Quad quad = {};
    quad.x = scene->player.x;
    quad.y = scene->player.y;
    quad.width = scene->player.width;
    quad.height = scene->player.height;
    quad.color = scene->player.color;

    submit_quad(scene->renderer, &quad);
    return true;
}
