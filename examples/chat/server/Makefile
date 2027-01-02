SRC   := $(shell find src/ -name "*.c")

NAME  := ex_chat-server
CC    ?= clang
CFLAGS = -Wall -Wextra -pedantic -I include/ -g

OBJ   := $(SRC:.c=.o)

.PHONY: all
all: $(NAME)

$(NAME): $(OBJ)
	$(CC) -o $(NAME) $(OBJ) $(CFLAGS) $(LDFLAGS)

.PHONY: clean 
clean:
	rm -f $(OBJ)
