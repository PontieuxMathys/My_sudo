/*
** EPITECH PROJECT, 2026
** strlen
** File description:
** strlen
*/

//Retourne le nombre de caracteres de str (sans le '\0').//
int my_strlen(char const *str)
{
    int count = 0;

    while (!(*str == '\0')){
        count++;
        str++;
    }
    return count;
}
