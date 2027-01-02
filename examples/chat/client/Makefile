SRC   := $(shell find src/ -name *.c)

NAME  := ex_chat-client
CC    ?= clang
CFLAGS = -Wall -Wextra -pedantic

OBJ   := $(SRC:.c=.o)

.PHONY: all
all: $(NAME)

$(NAME): $(OBJ)
	$(CC) -o $(NAME) $(OBJ) $(CFLAGS) $(LDFLAGS)

.PHONY: clean 
clean:
	rm -f $(OBJ)
