/*
** EPITECH PROJECT, 2026
** sudoers
** File description:
** Parses the sudoers file and checks user authorization.
*/

#include <stdlib.h>
#include "my.h"

static int get_rule_length(char *buffer, int line_start, int line_end)
{
    int current_position = line_start;

    while (current_position < line_end
        && buffer[current_position] != ' '
        && buffer[current_position] != '\t'
        && buffer[current_position] != '\n')
        current_position++;
    return current_position - line_start;
}

static int compare_username(char *buffer, int line_start,
    char *username, int line_end)
{
    int username_length = my_strlen(username);
    int character_index = 0;

    while (character_index < username_length
        && line_start + character_index < line_end
        && buffer[line_start + character_index]
        == username[character_index])
        character_index++;
    if (character_index == username_length
        && line_start + character_index <= line_end
        && (buffer[line_start + character_index] == ' '
            || buffer[line_start + character_index] == '\t'
            || buffer[line_start + character_index] == '\n'
            || buffer[line_start + character_index] == '\0'))
        return 1;
    return 0;
}

static char *copy_rule_name(char *buffer, int start, int end)
{
    int length = get_rule_length(buffer, start, end);
    char *name = malloc(length + 1);

    if (name == NULL)
        return NULL;
    my_strncpy(name, &buffer[start], length);
    name[length] = '\0';
    return name;
}

static int check_group_line(char *buffer, int line_start,
    int line_end, rule_t *rule)
{
    char *group_name = copy_rule_name(buffer, line_start + 1, line_end);
    int group_gid;
    int user_gid;
    int result;

    if (group_name == NULL)
        return 0;
    group_gid = get_group_gid(rule->group_buffer, group_name);
    user_gid = get_user_gid(rule->passwd_buffer, rule->username);
    result = is_user_in_group(rule->group_buffer, group_name,
        rule->username);
    if (group_gid != -1 && group_gid == user_gid)
        result = 1;
    free(group_name);
    return result;
}

static int check_rule_line(char *buffer, int line_start,
    int line_end, char *username)
{
    int rule_length;
    int username_length = my_strlen(username);

    rule_length = get_rule_length(buffer, line_start, line_end);
    if (rule_length != username_length)
        return 0;
    return compare_username(buffer, line_start, username, line_end);
}

static int check_entry(char *buffer, int start, int end, rule_t *rule)
{
    if (buffer[start] == '#' && is_digit_at(buffer, start + 1))
        return check_uid_rule(buffer, start + 1, rule);
    if (buffer[start] == '#')
        return 0;
    if (buffer[start] == '%' && buffer[start + 1] == '#'
        && is_digit_at(buffer, start + 2))
        return check_gid_rule(buffer, start + 2, rule);
    if (buffer[start] == '%')
        return check_group_line(buffer, start, end, rule);
    return check_rule_line(buffer, start, end, rule->username);
}

int check_username_rule(char *buffer, char *username,
    char *group_buffer, char *passwd_buffer)
{
    rule_t rule = {group_buffer, passwd_buffer, username};
    int index = 0;
    int line_start = 0;
    int line_end = 0;
    int match = 0;

    while (buffer[index] != '\0' && match == 0) {
        line_end = skip_line(buffer, index);
        line_start = skip_blanks(buffer, index, line_end);
        if (line_start < line_end)
            match = check_entry(buffer, line_start, line_end, &rule);
        index = line_end;
    }
    return match;
}
