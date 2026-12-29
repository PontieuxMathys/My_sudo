/*
** EPITECH PROJECT, 2026
** user
** File description:
** Retrieves user information from the system password database.
*/

#include <stdlib.h>
#include "my.h"

int get_user_uid(char *buffer, char *username)
{
    int index = find_entry(buffer, username);

    if (index == -1)
        return -1;
    return get_number_field(buffer, index, 2);
}

int get_user_gid(char *buffer, char *username)
{
    int index = find_entry(buffer, username);

    if (index == -1)
        return -1;
    return get_number_field(buffer, index, 3);
}

static int get_user_name_length(char *buffer, int index)
{
    int length = 0;

    while (buffer[index + length] != ':'
        && buffer[index + length] != '\0')
        length++;
    return length;
}

static char *copy_user_name(char *buffer, int line_start,
    int name_length)
{
    char *user_name;

    user_name = malloc(name_length + 1);
    if (user_name == NULL)
        return NULL;
    my_strncpy(user_name, &buffer[line_start], name_length);
    user_name[name_length] = '\0';
    return user_name;
}

char *get_user_name(char *buffer, int uid)
{
    int index = 0;
    int current_uid = 0;
    int line_start = 0;
    int name_length = 0;

    while (buffer[index] != '\0') {
        line_start = index;
        current_uid = get_number_field(buffer, line_start, 2);
        if (current_uid == uid) {
            name_length = get_user_name_length(buffer, line_start);
            return copy_user_name(buffer, line_start, name_length);
        }
        index = skip_line(buffer, index);
    }
    return NULL;
}
