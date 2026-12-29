/*
** EPITECH PROJECT, 2026
** G-PSU-100-LIL-1-1-mysudo-3
** File description:
** my_getnbr
*/

#include <limits.h>

static int is_digit(char character)
{
    return character >= '0' && character <= '9';
}

static int get_sign(char const *str, int *index)
{
    int sign = 1;

    if (str[*index] == '-') {
        sign = -1;
        (*index)++;
    } else if (str[*index] == '+')
        (*index)++;
    return sign;
}

static int get_limit(int sign)
{
    if (sign == -1)
        return INT_MAX;
    return INT_MAX;
}

static int has_overflow(int number, int digit, int limit)
{
    if (number > (limit - digit) / 10)
        return 1;
    return 0;
}

static int convert_number(char const *str, int *index, int sign)
{
    int number = 0;
    int digit = 0;
    int limit = get_limit(sign);

    while (is_digit(str[*index])) {
        digit = str[*index] - '0';
        if (has_overflow(number, digit, limit))
            return 0;
        number = number * 10 + digit;
        (*index)++;
    }
    return number * sign;
}

int my_getnbr(char const *str)
{
    int index = 0;
    int sign = 1;

    if (str == 0)
        return 0;
    sign = get_sign(str, &index);
    if (!is_digit(str[index]))
        return 0;
    return convert_number(str, &index, sign);
}
