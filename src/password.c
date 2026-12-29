/*
** EPITECH PROJECT, 2026
** G-PSU-100-LIL-1-1-mysudo-3
** File description:
** Handles password input and terminal echo control.
*/

#include "my.h"
#include <termios.h>
#include <unistd.h>
#include <stdlib.h>
#include <stdio.h>
#include <string.h>

static char *get_password_input(void)
{
    char *password = NULL;
    size_t password_capacity = 0;

    if (getline(&password, &password_capacity, stdin) == -1) {
        free(password);
        return NULL;
    }
    return password;
}

static void remove_password_newline(char *password)
{
    int length = my_strlen(password);

    if (length > 0 && password[length - 1] == '\n')
        password[length - 1] = '\0';
}

static int hide_input(struct termios *old_terminal)
{
    struct termios new_terminal;

    if (tcgetattr(STDIN_FILENO, old_terminal) == -1)
        return -1;
    new_terminal = *old_terminal;
    new_terminal.c_lflag &= ~ECHO;
    return tcsetattr(STDIN_FILENO, TCSANOW, &new_terminal);
}

static void show_prompt(char *username)
{
    my_puterr("[my_sudo] password for ");
    my_puterr(username);
    my_puterr(": ");
}

char *read_password(char *username)
{
    struct termios old_terminal;
    int is_tty = isatty(STDIN_FILENO);
    char *password;

    if (is_tty && hide_input(&old_terminal) == -1)
        return NULL;
    show_prompt(username);
    password = get_password_input();
    if (is_tty) {
        tcsetattr(STDIN_FILENO, TCSANOW, &old_terminal);
        write(STDERR_FILENO, "\n", 1);
    }
    if (password == NULL)
        return NULL;
    remove_password_newline(password);
    return password;
}
