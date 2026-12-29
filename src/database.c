/*
** EPITECH PROJECT, 2026
** G-PSU-100-LIL-1-1-mysudo-3
** File description:
** Provides functions to search and extract information from system files.
*/

#include "my.h"

int find_entry(char *buffer, char *name)
{
    int index = 0;
    int name_index = 0;

    while (buffer[index] != '\0') {
        name_index = 0;
        while (name[name_index] != '\0'
            && buffer[index + name_index] != '\0'
            && buffer[index + name_index] == name[name_index])
            name_index++;
        if (name[name_index] == '\0'
            && buffer[index + name_index] == ':')
            return index;
        while (buffer[index] != '\n' && buffer[index] != '\0')
            index++;
        if (buffer[index] == '\n')
            index++;
    }
    return -1;
}

int get_number_field(char *buffer, int entry_index,
    int separator_count)
{
    int index = entry_index;
    int separators = 0;

    while (separators < separator_count
        && buffer[index] != '\0') {
        if (buffer[index] == ':')
            separators++;
        index++;
    }
    if (separators != separator_count)
        return -1;
    if (buffer[index] < '0' || buffer[index] > '9')
        return -1;
    return my_getnbr(&buffer[index]);
}

int skip_line(char *buffer, int index)
{
    while (buffer[index] != '\n' && buffer[index] != '\0')
        index++;
    if (buffer[index] == '\n')
        index++;
    return index;
}

int skip_blanks(char *buffer, int index, int line_end)
{
    while (index < line_end
        && (buffer[index] == ' ' || buffer[index] == '\t'))
        index++;
    return index;
}
