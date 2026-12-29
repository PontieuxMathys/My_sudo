/*
** EPITECH PROJECT, 2026
** file
** File description:
** Handles file loading and reading operations.
*/

#include "my.h"
#include <sys/stat.h>
#include <fcntl.h>
#include <unistd.h>
#include <stdlib.h>

static int read_file(int fd, char *buffer, struct stat *info)
{
    int bytes_read;
    int total_read = 0;

    while (total_read < info->st_size) {
        bytes_read = read(fd, buffer + total_read,
            info->st_size - total_read);
        if (bytes_read <= 0)
            return MY_SUDO_EXIT_FAILLURE;
        total_read += bytes_read;
    }
    buffer[total_read] = '\0';
    return MY_SUDO_EXIT_SUCCESS;
}

int load_file(const char *path, char **buffer)
{
    struct stat info;
    int fd = open(path, O_RDONLY);
    int result;

    if (fd == -1 || fstat(fd, &info) == -1)
        return MY_SUDO_EXIT_FAILLURE;
    *buffer = malloc(info.st_size + 1);
    if (*buffer == NULL) {
        close(fd);
        return MY_SUDO_EXIT_FAILLURE;
    }
    result = read_file(fd, *buffer, &info);
    close(fd);
    if (result == MY_SUDO_EXIT_FAILLURE) {
        free(*buffer);
        *buffer = NULL;
    }
    return result;
}
