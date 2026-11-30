#ifndef RENDERER_H
#define RENDERER_H

#include "shader.h"

static constexpr GLuint TEXTURE_WIDTH = 320;
static constexpr GLuint TEXTURE_HEIGHT = 240;

typedef struct {
    GLuint vertex_shader_id;
    GLuint fragment_shader_id;
    GLuint shader_program_id;
    GLuint vertex_array_id;
    GLuint vertex_buffer_id;
    GLuint index_buffer_id;
    GLuint texture_id;
    GLuint pixels[TEXTURE_WIDTH * TEXTURE_HEIGHT];
} Renderer;

typedef struct {
    const char* vertex_shader_path;
    const char* fragment_shader_path;
} RendererConfig;

/**
 * @brief Create a renderer.
 *
 * @param[out] renderer The renderer to create.
 * @param[in] config The config for creating the renderer.
 *
 * @return True if the renderer was created successfully.
 */
bool create_renderer(Renderer* renderer, RendererConfig* config);

/**
 * @brief Destroy a renderer.
 *
 * @param[out] renderer The renderer to destroy.
 */
void destroy_renderer(Renderer* renderer);

/**
 * @brief Clear the current frame.
 *
 * @param[out] renderer The renderer to use.
 */
void clear_frame(Renderer* renderer);

/**
 * @brief Render the current frame.
 *
 * @param[out] renderer The renderer to use.
 */
void render_frame(Renderer* renderer);

/**
 * @brief A quad to be rendered in the current frame.
 */
typedef struct {
    GLint x;
    GLint y;
    GLint width;
    GLint height;
    GLuint color;
} Quad;

/**
 * @brief Submit a quad to be rendered in the current frame.
 *
 * @param[out] renderer The renderer to use.
 * @param[in] quad The quad to render.
 */
void submit_quad(Renderer* renderer, Quad* quad);

#endif

