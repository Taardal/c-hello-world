#ifndef WORLD_H
#define WORLD_H

#include "numbers.h"
#include "renderer.h"
#include "window.h"

typedef struct {
    i32 x;
    i32 y;
    i32 width;
    i32 height;
    u32 color;
} Player;

typedef struct {
    Player player;
    Window* window;  
    Renderer* renderer;
} Scene;

/**
 * @brief Create a scene.
 *
 * @param[out] scene The scene to create.
 *
 * @returns True if the scene was created successfully.
 */
bool create_scene(Scene* scene);

/**
 * @brief Update a scene.
 *
 * @param[out] scene The scene to update.
 * @param[in] timestep The time elapsed since the last update (a.k.a. delta time).
 *
 * @returns True if the scene was updated successfully.
 */
bool update_scene(Scene* scene, f64 timestep);

/**
 * @brief Render a scene.
 *
 * @param[out] scene The scene to render.
 *
 * @returns True if the scene was rendered successfully.
 */
bool render_scene(Scene* scene);

#endif
