/*
** EPITECH PROJECT, 2026
** my.h
** File description:
** Defines shared structures, constants and function prototypes.
*/

#ifndef MY_H
    #define MY_H

    #define MY_SUDO_EXIT_SUCCESS 0
    #define MY_SUDO_EXIT_FAILLURE 84
    #define NUMBER_OF_ATTEMPTS 3
    #define INPUT_CLOSED -1

typedef struct arguments_s {
    char *user;
    char *group;
    int command_index;
} arguments_t;

typedef struct rule_s {
    char *group_buffer;
    char *passwd_buffer;
    char *username;
} rule_t;

typedef struct target_ids_s {
    int uid;
    int gid;
    char *username;
} target_ids_t;

// Arguments //
int parse_arguments(int argc, char **argv, arguments_t *args);

// Files //
int load_file(const char *path, char **buffer);

// Database //
int find_entry(char *buffer, char *name);
int get_number_field(char *buffer, int entry_index,
    int separator_count);
int skip_line(char *buffer, int index);
int skip_blanks(char *buffer, int index, int line_end);

// Users //
int get_user_uid(char *buffer, char *username);
int get_user_gid(char *buffer, char *username);
char *get_user_name(char *buffer, int uid);

// Groups //
int get_group_gid(char *buffer, char *groupname);
char *get_group_name(char *buffer, int gid);
int is_user_in_group(char *group_buffer, char *groupname,
    char *username);

// Sudoers //
int is_digit_at(char *buffer, int index);
int check_uid_rule(char *buffer, int start, rule_t *rule);
int check_gid_rule(char *buffer, int start, rule_t *rule);
int check_username_rule(char *buffer, char *username,
    char *group_buffer, char *passwd_buffer);

// Authentication //
int authenticate_user(char *username);
char *read_password(char *username);

// Execution //
int execute_command(char **argv, int command_index,
    target_ids_t *ids);

// Library //
void my_putchar(char c);
int my_putstr(char const *str);
void my_puterr(char const *str);
int my_strlen(char const *str);
char *my_strcpy(char *dest, char const *src);
char *my_strdup(char const *src);
int my_strcmp(char const *s1, char const *s2);
int my_put_nbr(long long nb);
char *my_strncpy(char *dest, char const *src, int n);
int my_getnbr(char const *str);

#endif
