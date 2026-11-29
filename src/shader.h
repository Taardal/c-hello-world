#ifndef SHADER_H
#define SHADER_H

#include <glad/gl.h>

/**
 * @brief Create and compile a GLSL shader.
 *
 * Creates a shader object of the given type, uploads the source, and
 * compiles it.
 *
 * @param[in] type The type of the shader. Usually GL_VERTEX_SHADER or GL_FRAGMENT_SHADER.
 * @param[in] source The GLSL source code of the shader (null-terminated).
 * 
 * @return The ID of the created shader (always non-zero), or zero if an error occurred.
 */
GLuint create_shader(GLenum type, const GLchar* source);

/**
 * @brief Destroy a GLSL shader.
 *
 * @param[in] id The ID of the shader to destroy.
 */
void destroy_shader(GLuint id);

/**
 * @brief Create a shader program.
 *
 * @param[in] vertex_shader_id The ID of the vertex shader to link.
 * @param[in] fragment_shader_id The ID of the fragment shader to link.
 *
 * @return The ID of the created shader program (always non-zero), or zero if an error occurred.
 */
GLuint create_shader_program(GLuint vertex_shader_id, GLuint fragment_shader_id);

/**
 * @brief Destroy a shader program.
 *
 * @param[in] id The ID of the shader program to destroy.
 */
void destroy_shader_program(GLuint id);

#endif
