#include "shader.h"

#include <assert.h>
#include <stdio.h>
#include <string.h>

GLuint create_shader(GLenum type, const GLchar* source) {
    assert(type);
    assert(source);
    assert(strlen(source) > 0);

    GLuint shader_id = glCreateShader(type);

    GLsizei count = 1;
    GLint* length = nullptr; // Source string is assumed to be null-terminated
    glShaderSource(shader_id, count, &source, length);

    glCompileShader(shader_id);

    GLint compilation_status = 0;
    glGetShaderiv(shader_id, GL_COMPILE_STATUS, &compilation_status);

    bool compiled = compilation_status != 0;
    if (!compiled) {
        glDeleteShader(shader_id);
        GLsizei log_length = 0;
        GLchar message[1024];
        glGetShaderInfoLog(shader_id, sizeof(message), &log_length, message);
        fprintf(stderr, "Could not compile shader: %s\n", message);
        return 0;
    }

    return shader_id;
}

void destroy_shader(GLuint shader_id) {
    if (!shader_id) {
        return;
    }
    glDeleteShader(shader_id);
}

GLuint create_shader_program(GLuint vertex_shader_id, GLuint fragment_shader_id) {
    assert(vertex_shader_id);
    assert(fragment_shader_id);

    GLuint program_id = glCreateProgram();

    glAttachShader(program_id, vertex_shader_id);
    glAttachShader(program_id, fragment_shader_id);

    glLinkProgram(program_id);

    GLint link_status = 0;
    glGetProgramiv(program_id, GL_LINK_STATUS, &link_status);

    bool linked = link_status != 0;
    if (!linked) {
        glDeleteProgram(program_id);
        GLsizei log_length = 0;
        GLchar message[1024];
        glGetProgramInfoLog(program_id, sizeof(message), &log_length, message);
        fprintf(stderr, "Could not link shader program: %s\n", message);
        return 0;
    }

    glDetachShader(program_id, vertex_shader_id);
    glDetachShader(program_id, fragment_shader_id);

    return program_id;
}

void destroy_shader_program(GLuint program_id) {
    if (!program_id) {
        return;
    }
    glDeleteProgram(program_id);
}
