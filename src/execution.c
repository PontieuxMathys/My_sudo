/*
** EPITECH PROJECT, 2026
** execution
** File description:
** Handles command execution with the selected user and group privileges.
*/

#include "my.h"
#include <unistd.h>

int execute_command(char **argv, int command_index,
    target_ids_t *ids)
{
    if (setgid(ids->gid) == -1) {
        my_puterr("my_sudo: cannot set group\n");
        return MY_SUDO_EXIT_FAILLURE;
    }
    if (setuid(ids->uid) == -1) {
        my_puterr("my_sudo: cannot set user\n");
        return MY_SUDO_EXIT_FAILLURE;
    }
    if (execvp(argv[command_index], &argv[command_index]) == -1) {
        my_puterr("my_sudo: cannot execute command\n");
        return MY_SUDO_EXIT_FAILLURE;
    }
    return MY_SUDO_EXIT_SUCCESS;
}
