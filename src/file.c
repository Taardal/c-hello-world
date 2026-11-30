#include "file.h"
#include "numbers.h"

#include <stdio.h>
#include <stdlib.h>

/**
 * @brief Read a file into a null-terminated heap buffer.
 * @param path The path to the file.
 * @return Buffer owned by the caller, or nullptr on failure.
 */
const char* read_text_file(const char* path) {
    // Open file.
    // - [r] Open for reading. The file must already exist, and you can't write to it.
    // - [b] Binary mode. The bytes are delivered exactly as stored, with no translation.
    FILE* file = fopen(path, "rb");
    if (!file) {
        fprintf(stderr, "Could not open file on path [%s]\n", path);
        perror(path);
        return nullptr;
    }

    // Jump to the end of the file so ftell can report its length in bytes.
    if (fseek(file, 0, SEEK_END) != 0) {
        fclose(file);
        fprintf(stderr, "Could not find end of file on path [%s]\n", path);
        return nullptr;
    }

    // Get the file size from the length of the file.
    i64 file_size = ftell(file);
    if (file_size < 0) {
        fclose(file);
        fprintf(stderr, "Could not get size of file on path [%s]\n", path);
        return nullptr;
    }

    // Go back to the start of the file so fread reads from the beginning.
    rewind(file);

    // Allocate a buffer for the text. Add one byte for the '\0' terminator.
    char* buffer = malloc((size_t) file_size + 1);
    if (!buffer) {
        fclose(file);
        fprintf(stderr, "Could not allocate a buffer for file on path [%s]\n", path);
        return nullptr;
    }

    // Read the contents of the file into the buffer. 
    size_t file_bytes = fread(buffer, sizeof(*buffer), (size_t) file_size, file);
    fclose(file);
    if (file_bytes != (size_t) file_size) {
        free(buffer);
        fprintf(stderr, "Could not read contents of file on path [%s]\n", path);
        return nullptr;
    }

    // Manually add the '\0' terminator at the end of the string.
    buffer[file_size] = '\0'; 

    return buffer;
}
