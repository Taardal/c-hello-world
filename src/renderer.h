#ifndef RENDERER_H
#define RENDERER_H

#include "shader.h"

static constexpr GLuint WIDTH = 320;
static constexpr GLuint HEIGHT = 240;

typedef struct {
    GLuint vertex_shader_id;
    const char* vertex_shader_path;
    GLuint fragment_shader_id;
    const char* fragment_shader_path;
    GLuint shader_program_id;
    GLuint vertex_array_id;
    GLuint vertex_buffer_id;
    GLuint index_buffer_id;
    GLuint texture_id;
    GLuint pixels[WIDTH * HEIGHT];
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

void clear_frame(Renderer* renderer);

/**
 * @brief Render a single frame.
 *
 * @param[out] renderer The renderer to use.
 */
void render_frame(Renderer* renderer);

typedef struct {
    GLint x;
    GLint y;
    GLint width;
    GLint height;
    GLuint color;
} Quad;

/**
 * @brief Render a quad to the frame.
 *
 * @param[out] renderer The renderer to use.
 * @param[in] quad The quad to render.
 */
void render_quad(Renderer* renderer, Quad* quad);

#endif

