##
## EPITECH PROJECT, 2026
## Makefile
## File description:
## Compile my_sudo
##

MAKEFLAGS += -s

NAME = my_sudo
MAN_DIR = /usr/local/share/man/man1

CC = epiclang
CFLAGS = -Wall -Wextra -Iinclude -Ilib/my

SRC = src/my_sudo.c \
      src/file.c \
      src/database.c \
      src/arguments.c \
      src/user.c \
      src/group.c \
      src/sudoers.c \
      src/authentication.c \
      src/password.c \
      src/group_member.c \
      src/sudoers_id.c \
      src/execution.c

OBJ = $(SRC:.c=.o)

LIB_DIR = lib/my
LIB = $(LIB_DIR)/libmy.a

all: $(NAME)

$(NAME): $(OBJ) $(LIB)
	$(CC) $(OBJ) -L$(LIB_DIR) -lmy -lcrypt -o $(NAME)

$(LIB):
	$(MAKE) -C $(LIB_DIR)

$(OBJ): include/my.h

clean:
	rm -f $(OBJ)
	$(MAKE) -C $(LIB_DIR) clean

fclean: clean
	rm -f $(NAME)
	$(MAKE) -C $(LIB_DIR) fclean

re: fclean all

install:
	mkdir -p $(MAN_DIR)
	cp bonus/man/my_sudo.1 $(MAN_DIR)/

uninstall:
	rm -f $(MAN_DIR)/my_sudo.1

.PHONY: all clean fclean re install uninstall

-include Makefile.local