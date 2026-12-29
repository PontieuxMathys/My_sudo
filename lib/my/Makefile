##
## EPITECH PROJECT, 2026
## Makefile
## File description:
## Makefile for libmy
##

NAME = libmy.a

CC = epiclang
CFLAGS = -Wall -Wextra -I../../include

AR = ar
ARFLAGS = rcs

SRC = my_strlen.c \
      my_puterr.c \
      my_strcmp.c \
      my_getnbr.c \
      my_strncpy.c \
      my_putchar.c \
      my_putstr.c

OBJ = $(SRC:.c=.o)

all: $(NAME)

$(NAME): $(OBJ)
	$(AR) $(ARFLAGS) $(NAME) $(OBJ)

clean:
	rm -f $(OBJ)

fclean: clean
	rm -f $(NAME)

re: fclean all

.PHONY: all clean fclean re