/*
** EPITECH PROJECT, 2026
** group_members
** File description:
** Checks whether a user belongs to a specific group.
*/

#include "my.h"

static int member_matches(char *buffer, int index, char *username)
{
    int i = 0;

    while (username[i] != '\0' && buffer[index + i] == username[i])
        i++;
    return username[i] == '\0' && (buffer[index + i] == ','
        || buffer[index + i] == '\n' || buffer[index + i] == '\0');
}

static int check_members(char *buffer, int index, char *username)
{
    while (buffer[index] != '\n' && buffer[index] != '\0') {
        if (member_matches(buffer, index, username))
            return 1;
        while (buffer[index] != ',' && buffer[index] != '\n'
            && buffer[index] != '\0')
            index++;
        if (buffer[index] == ',')
            index++;
    }
    return 0;
}

int is_user_in_group(char *group_buffer, char *groupname,
    char *username)
{
    int index = find_entry(group_buffer, groupname);
    int separators = 0;

    if (index == -1)
        return 0;
    while (separators < 3 && group_buffer[index] != '\0'
        && group_buffer[index] != '\n') {
        if (group_buffer[index] == ':')
            separators++;
        index++;
    }
    if (separators != 3)
        return 0;
    return check_members(group_buffer, index, username);
}
