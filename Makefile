##
## GAUTHIER MALFILATRE, 2027
## GNET
## File description:
## Makefile for ginette cuz I reaaaly don't know how CMake is working...
##

SRC     := $(shell find src/ -name "*.c")

CC      ?= clang
CFLAGS  := -Wall -Wextra -I include/

OBJ     := $(patsubst src/%.c,build/%.o,$(SRC))

NAME    ?= libgnet.a

DEBUG   ?= 0

ifeq ($(DEBUG),1)
	CFLAGS += -g -pedantic
else
	CFLAGS += -Werror
endif

.PHONY: all
all: $(NAME)

$(NAME): $(OBJ)
	ar rc $(NAME) $(OBJ)

build/%.o: src/%.c
	mkdir -p $(dir $@)
	$(CC) $(CFLAGS) -o $@ -c $<

.PHONY: clean
clean:
	rm -f $(OBJ)

.PHONY: fclean
fclean: clean
	rm -f $(NAME)

.PHONY: re
re: fclean all

.PHONY: cowsay_%
cowsay_%:
	@echo " -------"
	@echo "| $(*F) |"
	@echo " -------"
	@echo "        \\   ^__^"
	@echo "         \\  (oo)\\_______"
	@echo "            (__)\\       )\\/\\"
	@echo "                ||----w |"
	@echo "                ||     ||"
