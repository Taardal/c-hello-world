#include "opengl.h"

void gl_print_context() {
    const GLubyte* vendor = glGetString(GL_VENDOR);
    const GLubyte* renderer = glGetString(GL_RENDERER);
    const GLubyte* opengl_version = glGetString(GL_VERSION);
    const GLubyte* glsl_version = glGetString(GL_SHADING_LANGUAGE_VERSION);

    GLint major_version = 0;
    glGetIntegerv(GL_MAJOR_VERSION, &major_version);

    GLint minor_version = 0;
    glGetIntegerv(GL_MINOR_VERSION, &minor_version);

    GLint extension_count = 0;
    glGetIntegerv(GL_NUM_EXTENSIONS, &extension_count);

    GLint max_texture_size = 0;
    glGetIntegerv(GL_MAX_TEXTURE_SIZE, &max_texture_size);

    printf("=== OpenGL ===\n");
    printf("Vendor:             %s\n", vendor ? (const char*) vendor : "Unknown");
    printf("Renderer:           %s\n", renderer ? (const char*) renderer : "Unknown");
    printf("Version:            %s (%d.%d)\n", opengl_version ? (const char*) opengl_version : "Unknown", major_version, minor_version);
    printf("GLSL Version:       %s\n", glsl_version ? (const char*) glsl_version : "Unknown");
    printf("Extensions:         %d supported\n", extension_count);
    printf("Max Texture Size:   %d x %d\n", max_texture_size, max_texture_size);
    printf("==============\n");
}

void gl_clear_errors(void) {
    while (glGetError() != GL_NO_ERROR);
}

void gl_log_errors(const char* tag, const char* file_name, int line_number) {
    GLenum error;
    while ((error = glGetError()) != GL_NO_ERROR) {
        fprintf(
            stderr, 
            "[OpenGL Error] (%s: 0x%X) in %s at %s:%d\n",
            gl_error_name(error), error, tag, file_name, line_number
        );
    }
}

const char* gl_error_name(GLenum error) {
    switch (error) {
        case GL_NO_ERROR:                      
            return "GL_NO_ERROR";
        case GL_INVALID_ENUM:                  
            return "GL_INVALID_ENUM";
        case GL_INVALID_VALUE:                 
            return "GL_INVALID_VALUE";
        case GL_INVALID_OPERATION:             
            return "GL_INVALID_OPERATION";
        case GL_OUT_OF_MEMORY:                 
            return "GL_OUT_OF_MEMORY";
        case GL_INVALID_FRAMEBUFFER_OPERATION: 
            return "GL_INVALID_FRAMEBUFFER_OPERATION";
        default:                               
            return "UNKNOWN_GL_ERROR";
    }
}
