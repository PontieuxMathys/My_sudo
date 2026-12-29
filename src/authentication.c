/*
** EPITECH PROJECT, 2026
** authentication
** File description:
** Handles user authentication and password verification.
*/

#include "my.h"
#include <crypt.h>
#include <stdlib.h>

static char *get_password_hash(char *buffer, int entry_index)
{
    int index = entry_index;
    int hash_length;
    char *hash;

    while (buffer[index] != ':' && buffer[index] != '\0')
        index++;
    if (buffer[index] == '\0')
        return NULL;
    index++;
    hash_length = index;
    while (buffer[index] != ':' && buffer[index] != '\0'
        && buffer[index] != '\n')
        index++;
    hash_length = index - hash_length;
    hash = malloc(hash_length + 1);
    if (hash == NULL)
        return NULL;
    my_strncpy(hash, buffer + index - hash_length, hash_length);
    hash[hash_length] = '\0';
    return hash;
}

static char *get_user_password_hash(char *username)
{
    char *shadow_buffer = NULL;
    char *password_hash;
    int entry_index;

    if (load_file("/etc/shadow", &shadow_buffer)
        == MY_SUDO_EXIT_FAILLURE)
        return NULL;
    entry_index = find_entry(shadow_buffer, username);
    if (entry_index == -1) {
        free(shadow_buffer);
        return NULL;
    }
    password_hash = get_password_hash(shadow_buffer, entry_index);
    free(shadow_buffer);
    return password_hash;
}

static int verify_password(char *password_hash, char *username)
{
    char *password = read_password(username);
    char *encrypted_password;
    int result = MY_SUDO_EXIT_FAILLURE;

    if (password == NULL)
        return INPUT_CLOSED;
    encrypted_password = crypt(password, password_hash);
    if (encrypted_password != NULL
        && my_strcmp(password_hash, encrypted_password) == 0)
        result = MY_SUDO_EXIT_SUCCESS;
    free(password);
    return result;
}

static int ask_password(char *password_hash, char *username)
{
    int attempts = 0;
    int result = MY_SUDO_EXIT_FAILLURE;

    while (attempts < NUMBER_OF_ATTEMPTS
        && result == MY_SUDO_EXIT_FAILLURE) {
        result = verify_password(password_hash, username);
        attempts++;
        if (result == MY_SUDO_EXIT_FAILLURE
            && attempts < NUMBER_OF_ATTEMPTS)
            my_puterr("Sorry, try again.\n");
    }
    return result;
}

int authenticate_user(char *username)
{
    char *password_hash = get_user_password_hash(username);
    int result;

    if (password_hash == NULL)
        return MY_SUDO_EXIT_FAILLURE;
    result = ask_password(password_hash, username);
    free(password_hash);
    if (result == MY_SUDO_EXIT_FAILLURE)
        my_puterr("my_sudo: 3 incorrect password attempts\n");
    if (result == MY_SUDO_EXIT_SUCCESS)
        return MY_SUDO_EXIT_SUCCESS;
    return MY_SUDO_EXIT_FAILLURE;
}
