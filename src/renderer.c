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

// The level of detail (i.e. mipmaps) of the texture.
static constexpr GLint TEXTURE_LEVEL_OF_DETAIL = 0; // 0 = The base image (i.e. no mipmaps used).

// How the GPU stores each pixel in the texture.
static constexpr GLint TEXTURE_INTERNAL_FORMAT = GL_RGBA8; // Four channels (RGBA), 8 bits each.

// The channel order of each pixel in the pixel array.
// Pixels are stored in the pixel array as ARGB (0xAARRGGBB).
// OpenGL reads channels from the lowest bits up, so the format reads in reverse: BGRA.
static constexpr GLenum PIXEL_FORMAT = GL_BGRA;

// The data type of each pixel in the pixel array, and how OpenGL should extract each channel 
// from each pixel when it uploads the array to the texture.
// - [UNSIGNED_INT_8_8_8_8] Each pixel is an unsigned 32-bit integer with four 8-bit channels.
// - [REV] The first channel in the format (the 'B' of BGRA) is taken from the lowest bits 
// instead of the highest, which turns the BGRA channel order into the 0xAARRGGBB layout.
static constexpr GLenum PIXEL_DATA_TYPE = GL_UNSIGNED_INT_8_8_8_8_REV;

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
    if (!vertex_array_id) {
        fprintf(stderr, "Could not create vertex array\n");
        return false;
    }
    renderer->vertex_array_id = vertex_array_id;

    glBindVertexArray(vertex_array_id);

    GLuint vertex_buffer_id = 0;
    glGenBuffers(1, &vertex_buffer_id);
    if (!vertex_buffer_id) {
        fprintf(stderr, "Could not create vertex buffer\n");
        return false;
    }
    renderer->vertex_buffer_id = vertex_buffer_id;

    glBindBuffer(GL_ARRAY_BUFFER, vertex_buffer_id);
    glBufferData(GL_ARRAY_BUFFER, sizeof(VERTICES), VERTICES, GL_STATIC_DRAW);

    GLuint index_buffer_id = 0;
    glGenBuffers(1, &index_buffer_id);
    if (!index_buffer_id) {
        fprintf(stderr, "Could not create index buffer\n");
        return false;
    }
    renderer->index_buffer_id = index_buffer_id;

    glBindBuffer(GL_ELEMENT_ARRAY_BUFFER, index_buffer_id);
    glBufferData(GL_ELEMENT_ARRAY_BUFFER, sizeof(INDICES), INDICES, GL_STATIC_DRAW);

    // -------------------------------------
    // Vertex layout & attributes
    // -------------------------------------

    // The byte offset between consecutive vertex attributes.
    GLsizei vertex_stride = sizeof(Vertex); 

    // Whether fixed-point integer data should be normalized, to [0, 1] for unsigned or [-1, 1] for signed, 
    // when converted to a float
    GLboolean vertex_normalized = GL_FALSE;

    // Position vertex attribute: `in vec4 position` @ vertex shader
    GLint position_location = glGetAttribLocation(renderer->shader_program_id, "position");
    GLint position_length = sizeof(VERTICES[0].position) / sizeof(VERTICES[0].position[0]);
    GLenum position_type = GL_FLOAT;
    u64 position_offset = offsetof(Vertex, position);

    // Define how to read the position vertex attribute from the vertex buffer, 
    // and enable it so the vertex shader can read it.
    glVertexAttribPointer(position_location, position_length, position_type, vertex_normalized, vertex_stride, (const GLvoid*) position_offset);
    glEnableVertexAttribArray(position_location);

    // Texture coordinate vertex attribute: `in vec2 texture_coordinate` @ vertex shader
    GLint texture_coordinate_location = glGetAttribLocation(renderer->shader_program_id, "texture_coordinate");
    GLint texture_coordinate_length = sizeof(VERTICES[0].texture_coordinate) / sizeof(VERTICES[0].texture_coordinate[0]);
    GLenum texture_coordinate_type = GL_FLOAT;
    u64 texture_coordinate_offset = offsetof(Vertex, texture_coordinate);
    
    // Define how to read the texture coordinate vertex attribute from the vertex buffer, 
    // and enable it so the vertex shader can read it.
    glVertexAttribPointer(texture_coordinate_location, texture_coordinate_length, texture_coordinate_type, vertex_normalized, vertex_stride, (const GLvoid*) texture_coordinate_offset);
    glEnableVertexAttribArray(texture_coordinate_location);

    // -------------------------------------
    // Texture
    // -------------------------------------

    GLuint texture_id = 0;
    glGenTextures(1, &texture_id);
    if (!texture_id) {
        fprintf(stderr, "Could not create texture\n");
        return false;
    }
    renderer->texture_id = texture_id;

    glBindTexture(GL_TEXTURE_2D, texture_id);

    glTexParameteri(GL_TEXTURE_2D, GL_TEXTURE_MIN_FILTER, GL_NEAREST);
    glTexParameteri(GL_TEXTURE_2D, GL_TEXTURE_MAG_FILTER, GL_NEAREST);
    glTexParameteri(GL_TEXTURE_2D, GL_TEXTURE_WRAP_S, GL_CLAMP_TO_EDGE);
    glTexParameteri(GL_TEXTURE_2D, GL_TEXTURE_WRAP_T, GL_CLAMP_TO_EDGE);

    constexpr GLint texture_border = 0; // Must be 0 (legacy parameter).
    const GLvoid* texture_data = nullptr; // Just allocate storage. Pixels will be uploaded later.
    glTexImage2D(GL_TEXTURE_2D, TEXTURE_LEVEL_OF_DETAIL, TEXTURE_INTERNAL_FORMAT, TEXTURE_WIDTH, TEXTURE_HEIGHT, texture_border, PIXEL_FORMAT, PIXEL_DATA_TYPE, texture_data);

    GLint texture_coordinate_uniform_location = glGetUniformLocation(shader_program_id, "texture_coordinate");
    constexpr GLint texture_slot = 0;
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

    // Upload pixels to the texture.
    constexpr GLint texture_x_offset = 0;
    constexpr GLint texture_y_offset = 0;
    const GLvoid* texture_data = renderer->pixels;
    glTexSubImage2D(GL_TEXTURE_2D, TEXTURE_LEVEL_OF_DETAIL, texture_x_offset, texture_y_offset, TEXTURE_WIDTH, TEXTURE_HEIGHT, PIXEL_FORMAT, PIXEL_DATA_TYPE, texture_data);

    // Draw the pixels to the screen.
    constexpr i32 index_count = sizeof(INDICES) / sizeof(INDICES[0]);
    constexpr GLenum index_type = GL_UNSIGNED_INT;
    constexpr GLvoid* index_offsets = nullptr;
    glDrawElements(GL_TRIANGLES, index_count, index_type, index_offsets);
}

void submit_quad(Renderer* renderer, Quad* quad) {
    assert(renderer);

    for (i32 y = quad->y; y < quad->y + quad->height; ++y) {
        if (y < 0) {
            continue;
        }
        if (y >= TEXTURE_HEIGHT) {
            break;
        }
        for (i32 x = quad->x; x < quad->x + quad->width; ++x) {
            if (x < 0) {
                continue;
            }
            if (x >= TEXTURE_WIDTH) {
                break;
            }
            renderer->pixels[x + y * TEXTURE_WIDTH] = quad->color;
        }
    }
}
