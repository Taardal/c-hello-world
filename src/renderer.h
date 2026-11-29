#ifndef RENDERER_H
#define RENDERER_H

#include "shader.h"

typedef struct {
    GLuint vertex_shader_id;
    const char* vertex_shader_path;
    GLuint fragment_shader_id;
    const char* fragment_shader_path;
    GLuint shader_program_id;
    GLuint vertex_array_id;
    GLuint vertex_buffer_id;
    GLuint index_buffer_id;
} Renderer;

/**
 * @brief Create a renderer.
 *
 * @param[out] renderer The renderer to create.
 */
bool create_renderer(Renderer* renderer);

/**
 * @brief Destroy a renderer.
 *
 * @param[out] renderer The renderer to destroy.
 */
void destroy_renderer(Renderer* renderer);

/**
 * @brief Render a single frame.
 *
 * @param[out] renderer The renderer to use.
 */
void render_frame(Renderer* renderer);

#endif

