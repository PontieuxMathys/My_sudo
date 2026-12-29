/*
** EPITECH PROJECT, 2026
** arguments
** File description:
** Handles command-line argument parsing and option validation.
*/

#include <stdlib.h>
#include "my.h"

static int parse_option(int argc, char **argv, int *i,
    arguments_t *args)
{
    if (my_strcmp(argv[*i], "-u") != 0
        && my_strcmp(argv[*i], "-g") != 0)
        return 0;
    if (*i + 1 >= argc) {
        my_puterr("my_sudo: option requires an argument\n");
        return MY_SUDO_EXIT_FAILLURE;
    }
    if (my_strcmp(argv[*i], "-u") == 0)
        args->user = argv[*i + 1];
    else
        args->group = argv[*i + 1];
    *i += 2;
    return 1;
}

int parse_arguments(int argc, char **argv, arguments_t *args)
{
    int i = 1;

    args->user = "root";
    args->group = NULL;
    args->command_index = argc;
    while (i < argc && args->command_index == argc) {
        if (parse_option(argc, argv, &i, args) == MY_SUDO_EXIT_FAILLURE)
            return MY_SUDO_EXIT_FAILLURE;
        if (args->command_index == argc && argv[i][0] == '-') {
            my_puterr("my_sudo: invalid option '");
            my_puterr(&argv[i][1]);
            my_puterr("'\n");
            return MY_SUDO_EXIT_FAILLURE;
        }
        if (args->command_index == argc)
            args->command_index = i;
    }
    if (args->command_index == argc)
        return MY_SUDO_EXIT_FAILLURE;
    return MY_SUDO_EXIT_SUCCESS;
}
