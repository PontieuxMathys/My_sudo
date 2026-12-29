/*
** EPITECH PROJECT, 2026
** strcmp
** File description:
** strcmp
*/

int my_strcmp(char const *str1, char const *str2)
{
    int i = 0;

    while (str1[i] != '\0' && str2[i] != '\0'
        && str1[i] == str2[i]) {
        i++;
    }
    if (str1[i] == '\0' && str2[i] == '\0') {
        return 0;
    }
    return 1;
}
