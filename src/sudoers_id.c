/*
** EPITECH PROJECT, 2026
** sudoers_id
** File description:
** Checks user and group identification rules in the sudoers file.
*/

#include <stdlib.h>
#include "my.h"

int is_digit_at(char *buffer, int index)
{
    return buffer[index] >= '0' && buffer[index] <= '9';
}

int check_uid_rule(char *buffer, int start, rule_t *rule)
{
    int rule_uid = my_getnbr(&buffer[start]);
    int user_uid = get_user_uid(rule->passwd_buffer, rule->username);

    return user_uid != -1 && rule_uid == user_uid;
}

int check_gid_rule(char *buffer, int start, rule_t *rule)
{
    int gid = my_getnbr(&buffer[start]);
    char *group_name;
    int result;

    if (get_user_gid(rule->passwd_buffer, rule->username) == gid)
        return 1;
    group_name = get_group_name(rule->group_buffer, gid);
    if (group_name == NULL)
        return 0;
    result = is_user_in_group(rule->group_buffer, group_name,
        rule->username);
    free(group_name);
    return result;
}
