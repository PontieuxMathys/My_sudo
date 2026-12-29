/*
** EPITECH PROJECT, 2026
** my_sudo
** File description:
** Contains the main program flow and coordinates the sudo operations.
*/

#include "my.h"
#include <unistd.h>
#include <stdlib.h>

static void display_usage(int error)
{
    if (error == 1)
        my_puterr("usage: ./my_sudo -h\n"
            "usage: ./my_sudo [-ug] [command [args ...]]\n");
    else
        my_putstr("usage: ./my_sudo -h\n"
            "usage: ./my_sudo [-ug] [command [args ...]]\n");
}

static void free_buffers(char *passwd_buffer,
    char *group_buffer, char *sudoers_buffer)
{
    free(passwd_buffer);
    free(group_buffer);
    free(sudoers_buffer);
}

static int load_files(char **passwd_buffer, char **group_buffer,
    char **sudoers_buffer)
{
    if (load_file("/etc/passwd", passwd_buffer) == MY_SUDO_EXIT_FAILLURE) {
        my_puterr("Cannot load /etc/passwd\n");
        return MY_SUDO_EXIT_FAILLURE;
    }
    if (load_file("/etc/group", group_buffer) == MY_SUDO_EXIT_FAILLURE) {
        my_puterr("my_sudo: cannot load /etc/group\n");
        free_buffers(*passwd_buffer, *group_buffer, *sudoers_buffer);
        return MY_SUDO_EXIT_FAILLURE;
    }
    if (load_file("/etc/sudoers", sudoers_buffer)
        == MY_SUDO_EXIT_FAILLURE) {
        my_puterr("my_sudo: cannot load /etc/sudoers\n");
        free_buffers(*passwd_buffer, *group_buffer, *sudoers_buffer);
        return MY_SUDO_EXIT_FAILLURE;
    }
    return MY_SUDO_EXIT_SUCCESS;
}

static int get_current_user(char *passwd_buffer,
    char *sudoers_buffer, char *group_buffer, int uid)
{
    char *username = get_user_name(passwd_buffer, uid);
    int result;

    if (username == NULL)
        return MY_SUDO_EXIT_FAILLURE;
    if (check_username_rule(sudoers_buffer, username,
            group_buffer, passwd_buffer) == 0) {
        my_puterr(username);
        my_puterr(" is not in the my_sudoers file.\n");
        free(username);
        return MY_SUDO_EXIT_FAILLURE;
    }
    result = MY_SUDO_EXIT_SUCCESS;
    if (uid != 0)
        result = authenticate_user(username);
    free(username);
    return result;
}

static int get_target_ids(arguments_t *args, char *passwd_buffer,
    char *group_buffer, target_ids_t *ids)
{
    ids->username = args->user;
    ids->uid = get_user_uid(passwd_buffer, args->user);
    if (args->group != NULL)
        ids->gid = get_group_gid(group_buffer, args->group);
    else
        ids->gid = get_user_gid(passwd_buffer, args->user);
    if (ids->uid == -1) {
        my_puterr("my_sudo: user does not exist.\n");
        return MY_SUDO_EXIT_FAILLURE;
    }
    if (ids->gid == -1) {
        my_puterr("my_sudo: group does not exist.\n");
        return MY_SUDO_EXIT_FAILLURE;
    }
    return MY_SUDO_EXIT_SUCCESS;
}

static int run_sudo(arguments_t *args, char **argv)
{
    char *passwd_buffer = NULL;
    char *group_buffer = NULL;
    char *sudoers_buffer = NULL;
    target_ids_t ids;
    int result;

    if (load_files(&passwd_buffer, &group_buffer, &sudoers_buffer)
        == MY_SUDO_EXIT_FAILLURE)
        return MY_SUDO_EXIT_FAILLURE;
    result = get_target_ids(args, passwd_buffer, group_buffer, &ids);
    if (result == MY_SUDO_EXIT_SUCCESS)
        result = get_current_user(passwd_buffer, sudoers_buffer,
            group_buffer, getuid());
    if (result == MY_SUDO_EXIT_SUCCESS)
        result = execute_command(argv, args->command_index, &ids);
    free_buffers(passwd_buffer, group_buffer, sudoers_buffer);
    return result;
}

int main(int argc, char **argv)
{
    arguments_t args;

    if (argc == 2 && my_strcmp(argv[1], "-h") == 0) {
        display_usage(0);
        return MY_SUDO_EXIT_SUCCESS;
    }
    if (parse_arguments(argc, argv, &args) == MY_SUDO_EXIT_FAILLURE) {
        display_usage(1);
        return MY_SUDO_EXIT_FAILLURE;
    }
    return run_sudo(&args, argv);
}
