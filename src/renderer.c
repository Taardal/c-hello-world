#include "renderer.h"
#include "file.h"
#include "numbers.h"
#include "shader.h"

#include <assert.h>
#include <stddef.h>
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

typedef struct {
    GLfloat position[4]; // x, y, z, w
    GLfloat color[4]; // r, g, b, a
} Vertex;

static constexpr Vertex VERTICES[] = {
    {{ -0.5f, -0.5f, 0.0f, 1.0f }, { 1.0f, 0.0f, 0.0f, 1.0f }},
    {{ 0.5f, -0.5f, 0.0f, 1.0f }, { 0.0f, 1.0f, 0.0f, 1.0f }},
    {{ 0.0f,  0.5f, 0.0f, 1.0f }, { 0.0f, 0.0f, 1.0f, 1.0f }}
};

static constexpr GLuint INDICES[] = { 0, 1, 2 };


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
        fprintf(stderr, "Could not create vertex shader");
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
        fprintf(stderr, "Could not create fragment shader");
        return false;
    }
    renderer->fragment_shader_id = fragment_shader_id;

    GLuint shader_program_id = create_shader_program(vertex_shader_id, fragment_shader_id);
    if (!shader_program_id) {
        fprintf(stderr, "Could not create shader program");
        return false;
    }
    renderer->shader_program_id = shader_program_id;

    glUseProgram(shader_program_id);

    // -------------------------------------
    // Vertices & Indices
    // -------------------------------------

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

    GLuint vertex_array_id = 0;
    glGenVertexArrays(1, &vertex_array_id);
    renderer->vertex_array_id = vertex_array_id;

    glBindVertexArray(vertex_array_id);
    glBindBuffer(GL_ARRAY_BUFFER, vertex_buffer_id);
    glBindBuffer(GL_ELEMENT_ARRAY_BUFFER, index_buffer_id);

    GLint position_location = glGetAttribLocation(renderer->shader_program_id, "position");
    GLint position_length = sizeof(VERTICES[0].position) / sizeof(VERTICES[0].position[0]);
    GLenum position_type = GL_FLOAT;
    u64 position_offset = offsetof(Vertex, position);

    GLint color_location = glGetAttribLocation(renderer->shader_program_id, "color");
    GLint color_length = sizeof(VERTICES[0].color) / sizeof(VERTICES[0].color[0]);
    GLenum color_type = GL_FLOAT;
    u64 color_offset = offsetof(Vertex, color);

    GLboolean normalized = GL_FALSE;
    GLsizei stride = sizeof(Vertex);

    glEnableVertexAttribArray(position_location);
    glVertexAttribPointer(position_location, position_length, position_type, normalized, stride, (const GLvoid*) position_offset);

    glEnableVertexAttribArray(color_location);
    glVertexAttribPointer(color_location, color_length, color_type, normalized, stride, (const GLvoid*) color_offset);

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
    if (renderer->vertex_array_id > 0) {
        glDeleteVertexArrays(1, &renderer->vertex_array_id);
    }
    if (renderer->index_buffer_id) {
        glDeleteBuffers(1, &renderer->index_buffer_id);
    }
    if (renderer->vertex_buffer_id) {
        glDeleteBuffers(1, &renderer->vertex_buffer_id);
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

void render_frame(Renderer* renderer) {
    assert(renderer);

    glClear(GL_COLOR_BUFFER_BIT);

    constexpr i32 index_count = sizeof(INDICES) / sizeof(INDICES[0]);
    constexpr GLenum index_type = GL_UNSIGNED_INT;
    constexpr GLvoid* index_offsets = nullptr;
    glDrawElements(GL_TRIANGLES, index_count, index_type, index_offsets);
}
