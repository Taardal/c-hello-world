#ifndef FILE_H
#define FILE_H

/**
 * @brief Read the contents of a text file on the file system.
 *
 * @param[in] path The path to the file.
 *
 * @return The contents of the file as a null-terminated string.
 */
const char* read_text_file(const char* path);

#endif
