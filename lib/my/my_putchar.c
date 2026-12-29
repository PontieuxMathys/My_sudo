/*
** EPITECH PROJECT, 2026
** my_putchar
** File description:
** affiche un caractere sur la sortie standard
*/

#include <unistd.h>

void my_putchar(char c)
{
    write(1, &c, 1);
}
