/*
** EPITECH PROJECT, 2026
** putstr
** File description:
** affiche une chaine de caracteres
*/

#include "my.h"

int my_putstr(char const *str)
{
    int count = 0;

    while (*str != '\0') {
        my_putchar(*str);
        count++;
        str++;
    }
    return count;
}
