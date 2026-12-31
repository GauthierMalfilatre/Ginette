##
## FREE PROJECT, 2026
## KRONKNET
## File description:
## Makefile for gnet tests
##

SRC = 	client.c

LDFLAGS += -L../../Debug -lgnet -Wl,-rpath=../../Debug
CFLAGS += -I../../include/

OBJ = $(SRC:.c=.o)

CC = clang

NAME = client

all: $(NAME)

$(NAME): $(OBJ)
	$(CC) $(CFLAGS) -o $(NAME) $(OBJ) $(LDFLAGS)

clean:
	rm -f $(OBJ)

fclean: clean
	rm -f $(NAME)

re: fclean all
