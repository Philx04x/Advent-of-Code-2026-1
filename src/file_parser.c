//
// Created by Philipp Volkmer on 16.12.26.
//

#include "../include/file_parser.h"

#include <stdio.h>
#include <fcntl.h>
#include <unistd.h>


int parse_file(const char* path, char *out, int out_size) {
    if (path == nullptr || path == NULL) {
        perror("[file_parser] Error: empty file path was given");
        return -1;
    }

    if (out == nullptr || out == NULL) {
        perror("[file_parser] Error: empty out buffer was provided");
    }

    const int file_fd = open(path, O_RDONLY);
    if (file_fd < 1) {
        perror("[file_parser] Error: failed opening file descriptor");
        return -1;
    }

    const ssize_t n_read = read(file_fd, out, out_size);
    if (n_read < 1) {
        perror("[file_parser] Error: failed reading from file");
        return -1;
    }

    close(file_fd);

    return 1;
};
