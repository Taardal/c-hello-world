#ifndef WORLD_H
#define WORLD_H

#include "keyboard.h"
#include "numbers.h"
#include "renderer.h"
#include "window.h"

typedef struct {
    f32 x;
    f32 y;
    i32 width;
    i32 height;
    u32 color;
    i32 direction_x;
    i32 direction_y;
} Player;

typedef struct {
    Player player;
    Window* window;  
    Renderer* renderer;
    Keyboard* keyboard;
} Scene;

typedef struct {
    Window* window;  
    Renderer* renderer;
    Keyboard* keyboard;
} SceneConfig;

/**
 * @brief Create a scene.
 *
 * @param[out] scene The scene to create.
 * @param[in] config The config for creating the scene.
 *
 * @returns True if the scene was created successfully.
 */
bool create_scene(Scene* scene, SceneConfig* config);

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
