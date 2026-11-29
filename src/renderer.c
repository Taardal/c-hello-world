#include "renderer.h"
#include "file.h"
#include "numbers.h"
#include "shader.h"

#include <OpenGL/gl.h>
#include <assert.h>
#include <stddef.h>
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

typedef struct {
    GLfloat position[4]; // x, y, z, w
    GLfloat texture_coordinate[2]; // u, v
} Vertex;

static constexpr Vertex VERTICES[] = {
    {{ -1.0f, -1.0f, 0.0f, 1.0f }, { 0.0f, 1.0f }}, // Bottom-left
    {{  1.0f, -1.0f, 0.0f, 1.0f }, { 1.0f, 1.0f }}, // Bottom-right
    {{  1.0f,  1.0f, 0.0f, 1.0f }, { 1.0f, 0.0f }}, // Top-right
    {{ -1.0f,  1.0f, 0.0f, 1.0f }, { 0.0f, 0.0f }}  // Top-left
};

static constexpr GLuint INDICES[] = { 0, 1, 2, 2, 3, 0 };


bool create_renderer(Renderer* renderer) {
    assert(renderer);

    // -------------------------------------
    // Shaders
    // -------------------------------------

    assert(renderer->vertex_shader_path);
    assert(strlen(renderer->vertex_shader_path) > 0);
    const char* vertex_shader_source = read_text_file(renderer->vertex_shader_path);

    if (!vertex_shader_source || strlen(vertex_shader_source) <= 0) {
        fprintf(stderr, "Could not read vertex shader source\n");
        return false;
    }

    GLuint vertex_shader_id = create_shader(GL_VERTEX_SHADER, vertex_shader_source);
    free((void*) vertex_shader_source);

    if (!vertex_shader_id) {
        fprintf(stderr, "Could not create vertex shader\n");
        return false;
    }
    renderer->vertex_shader_id = vertex_shader_id;

    assert(renderer->fragment_shader_path);
    assert(strlen(renderer->fragment_shader_path) > 0);
    const char* fragment_shader_source = read_text_file(renderer->fragment_shader_path);

    if (!fragment_shader_source || strlen(fragment_shader_source) <= 0) {
        fprintf(stderr, "Could not read fragment shader source\n");
        return false;
    }

    GLuint fragment_shader_id = create_shader(GL_FRAGMENT_SHADER, fragment_shader_source);
    free((void*) fragment_shader_source);

    if (!fragment_shader_id) {
        fprintf(stderr, "Could not create fragment shader\n");
        return false;
    }
    renderer->fragment_shader_id = fragment_shader_id;

    GLuint shader_program_id = create_shader_program(vertex_shader_id, fragment_shader_id);
    if (!shader_program_id) {
        fprintf(stderr, "Could not create shader program\n");
        return false;
    }
    renderer->shader_program_id = shader_program_id;

    glUseProgram(shader_program_id);

    // -------------------------------------
    // Vertices & Indices
    // -------------------------------------

    GLuint vertex_array_id = 0;
    glGenVertexArrays(1, &vertex_array_id);
    renderer->vertex_array_id = vertex_array_id;

    glBindVertexArray(vertex_array_id);

    GLuint vertex_buffer_id = 0;
    glGenBuffers(1, &vertex_buffer_id);
    renderer->vertex_buffer_id = vertex_buffer_id;

    glBindBuffer(GL_ARRAY_BUFFER, vertex_buffer_id);
    glBufferData(GL_ARRAY_BUFFER, sizeof(VERTICES), VERTICES, GL_STATIC_DRAW);

    GLuint index_buffer_id = 0;
    glGenBuffers(1, &index_buffer_id);
    renderer->index_buffer_id = index_buffer_id;

    glBindBuffer(GL_ELEMENT_ARRAY_BUFFER, index_buffer_id);
    glBufferData(GL_ELEMENT_ARRAY_BUFFER, sizeof(INDICES), INDICES, GL_STATIC_DRAW);

    GLint position_location = glGetAttribLocation(renderer->shader_program_id, "position");
    GLint position_length = sizeof(VERTICES[0].position) / sizeof(VERTICES[0].position[0]);
    GLenum position_type = GL_FLOAT;
    u64 position_offset = offsetof(Vertex, position);

    GLint texture_coordinate_location = glGetAttribLocation(renderer->shader_program_id, "texture_coordinate");
    GLint texture_coordinate_length = sizeof(VERTICES[0].texture_coordinate) / sizeof(VERTICES[0].texture_coordinate[0]);
    GLenum texture_coordinate_type = GL_FLOAT;
    u64 texture_coordinate_offset = offsetof(Vertex, texture_coordinate);

    GLboolean normalized = GL_FALSE;
    GLsizei stride = sizeof(Vertex);

    glEnableVertexAttribArray(position_location);
    glVertexAttribPointer(position_location, position_length, position_type, normalized, stride, (const GLvoid*) position_offset);

    glEnableVertexAttribArray(texture_coordinate_location);
    glVertexAttribPointer(texture_coordinate_location, texture_coordinate_length, texture_coordinate_type, normalized, stride, (const GLvoid*) texture_coordinate_offset);

    // -------------------------------------
    // Texture
    // -------------------------------------

    GLuint texture_id = 0;
    glGenTextures(1, &texture_id);
    renderer->texture_id = texture_id;

    glBindTexture(GL_TEXTURE_2D, texture_id);

    glTexParameteri(GL_TEXTURE_2D, GL_TEXTURE_MIN_FILTER, GL_NEAREST);
    glTexParameteri(GL_TEXTURE_2D, GL_TEXTURE_MAG_FILTER, GL_NEAREST);
    glTexParameteri(GL_TEXTURE_2D, GL_TEXTURE_WRAP_S, GL_CLAMP_TO_EDGE);
    glTexParameteri(GL_TEXTURE_2D, GL_TEXTURE_WRAP_T, GL_CLAMP_TO_EDGE);

    GLint level = 0;
    GLint internal_format = GL_RGBA8;
    GLsizei width = 320;
    GLsizei height = 240;
    GLint border = 0;
    GLenum format = GL_BGRA;
    GLenum type = GL_UNSIGNED_INT_8_8_8_8_REV;
    const GLvoid* data = nullptr;
    glTexImage2D(GL_TEXTURE_2D, level, internal_format, width, height, border, format, type, data);

    GLint texture_coordinate_uniform_location = glGetUniformLocation(shader_program_id, "texture_coordinate");
    GLint texture_slot = 0;
    glUniform1i(texture_coordinate_uniform_location, texture_slot);

    // -------------------------------------
    // Rendering config
    // -------------------------------------

    glClearColor(0.0f, 0.0f, 0.0f, 1);
    return true;
}

void destroy_renderer(Renderer* renderer) {
    if (!renderer) {
        return;
    }
    if (renderer->texture_id > 0) {
        glDeleteTextures(1, &renderer->texture_id);
    }
    if (renderer->index_buffer_id > 0) {
        glDeleteBuffers(1, &renderer->index_buffer_id);
    }
    if (renderer->vertex_buffer_id > 0) {
        glDeleteBuffers(1, &renderer->vertex_buffer_id);
    }
    if (renderer->vertex_array_id > 0) {
        glDeleteVertexArrays(1, &renderer->vertex_array_id);
    }
    if (renderer->shader_program_id > 0) {
        destroy_shader_program(renderer->shader_program_id);
    }
    if (renderer->fragment_shader_id > 0) {
        destroy_shader(renderer->fragment_shader_id);
    }
    if (renderer->fragment_shader_id > 0) {
        destroy_shader(renderer->vertex_shader_id);
    }
}

void clear_frame(Renderer* renderer) {
    assert(renderer);
    memset(renderer->pixels, 0, sizeof(renderer->pixels));
    glClear(GL_COLOR_BUFFER_BIT);
}

void render_frame(Renderer* renderer) {
    assert(renderer);

    glBindTexture(GL_TEXTURE_2D, renderer->texture_id);

    constexpr GLint level = 0;
    constexpr GLint internal_format = GL_RGBA8;
    constexpr GLint border = 0;
    constexpr GLenum format = GL_BGRA;
    constexpr GLenum type = GL_UNSIGNED_INT_8_8_8_8_REV;
    const GLvoid* data = renderer->pixels;
    glTexImage2D(GL_TEXTURE_2D, level, internal_format, WIDTH, HEIGHT, border, format, type, data);

    constexpr i32 index_count = sizeof(INDICES) / sizeof(INDICES[0]);
    constexpr GLenum index_type = GL_UNSIGNED_INT;
    constexpr GLvoid* index_offsets = nullptr;
    glDrawElements(GL_TRIANGLES, index_count, index_type, index_offsets);
}

void render_quad(Renderer* renderer, Quad* quad) {
    assert(renderer);

    for (i32 y = quad->y; y < quad->y + quad->height; ++y) {
        if (y < 0) {
            continue;
        }
        if (y >= HEIGHT) {
            break;
        }
        for (i32 x = quad->x; x < quad->x + quad->width; ++x) {
            if (x < 0) {
                continue;
            }
            if (x >= WIDTH) {
                break;
            }
            renderer->pixels[x + y * WIDTH] = quad->color;
        }
    }
}
