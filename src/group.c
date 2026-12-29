/*
** EPITECH PROJECT, 2026
** group
** File description:
** Retrieves group information from the system group database.
*/

#include <stdlib.h>
#include "my.h"

int get_group_gid(char *buffer, char *groupname)
{
    int index = find_entry(buffer, groupname);

    if (index == -1)
        return -1;
    return get_number_field(buffer, index, 2);
}

static int get_group_name_length(char *buffer, int index)
{
    int length = 0;

    while (buffer[index + length] != ':'
        && buffer[index + length] != '\0')
        length++;
    return length;
}

static char *copy_group_name(char *buffer, int line_start,
    int name_length)
{
    char *group_name;

    group_name = malloc(name_length + 1);
    if (group_name == NULL)
        return NULL;
    my_strncpy(group_name, &buffer[line_start], name_length);
    group_name[name_length] = '\0';
    return group_name;
}

char *get_group_name(char *buffer, int gid)
{
    int index = 0;
    int current_gid = 0;
    int line_start = 0;
    int name_length = 0;

    while (buffer[index] != '\0') {
        line_start = index;
        current_gid = get_number_field(buffer, line_start, 2);
        if (current_gid == gid) {
            name_length = get_group_name_length(buffer, line_start);
            return copy_group_name(buffer, line_start, name_length);
        }
        index = skip_line(buffer, index);
    }
    return NULL;
}
