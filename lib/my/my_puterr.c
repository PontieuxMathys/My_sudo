/*
** EPITECH PROJECT, 2026
** my_puterr
** File description:
** Écrit une chaîne sur la sortie d'erreur (fd 2).
*/

#include "my.h"
#include <unistd.h>

void my_puterr(char const *str)
{
    write(2, str, my_strlen(str));
}
