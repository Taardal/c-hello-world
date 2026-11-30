#ifndef OPENGL_H
#define OPENGL_H

#include <glad/gl.h>

#include <stdio.h>

#ifndef NDEBUG
    #define GL_CALL(x) \
        do { \
            gl_clear_errors(); \
            x; \
            gl_log_call(#x, __FILE_NAME__, __LINE__); \
        } while (false)
#else
    #define GL_CALL(x) x
#endif

/**
 * @brief Print information about OpenGL.
 *
 * Prints contextual information like version numbers and similar.
 */
void gl_print_context();

/**
 * @brief Clear all pending OpenGL errors.
 */
void gl_clear_errors();

/**
 * @brief Log all pending OpenGL errors.
 *
 * @param[in] tag A log tag to include in the error message.
 * @param[in] file_name The file name where the error occurred.
 * @param[in] line_number The line number in the file where the error occurred.
 */
void gl_log_errors(const char* tag, const char* file_name, int line_number);

/**
 * @brief Get the name of an OpenGL error.
 *
 * @param[in] error The OpenGL error.
 *
 * @return The name of the OpenGL error.
 */
const char* gl_error_name(GLenum error);

#endif
