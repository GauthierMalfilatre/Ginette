##
## GAUTHIER MALFILATRE, 2027
## GNET
## File description:
## Makefile for ginette cuz I reaaaly don't know how CMake is working...
##

include mak/pimp.mak

FFEFE    := $(shell printf "$(1)\n")
SRC      := $(shell find src/ -name "*.c")
TESTSRC  := $(shell find tests/unit/ -name "*.c")

CC       ?= clang
CFLAGS   := -Wall -Wextra -I include/ -MP -MD
LDFLAGS   = -lm

OBJ      := $(patsubst src/%.c,build/%.o,$(SRC))

NAME     ?= libgnet.a
TESTNAME := unit_tests

DEBUG    ?= 0

# NOTE: Check if we're compiling in debug/release mode
ifeq ($(DEBUG),1)
	CFLAGS += -g -pedantic
else
	CFLAGS += -Werror
endif

# NOTE: Check if we call the tests
ifeq ($(MAKECMDGOALS), tests)
	LDFLAGS += -lcriterion
	LDFLAGS += -L. -lgnet
endif

.PHONY: all
all: $(NAME)

$(NAME): $(OBJ)
	@ar rc $(NAME) $(OBJ)

build/%.o: src/%.c
	@mkdir -p $(dir $@)
	@echo "\e[90m→\e[33m Building \"$<\" \e[0m"
	@echo "\e[90m→ Flags:   ($(CFLAGS)) \e[0m"
	@$(CC) $(CFLAGS) -o $@ -c $<
	@echo "\e[90m→\e[36m Done!    \"$@\"\e[0m"

.PHONY: clean
clean:
	@rm -f $(OBJ)
	@echo "\e[90m→\e[31m Cleaned!"

.PHONY: fclean
fclean: clean
	@echo "\e[90m→ Removing \"$(NAME)\""
	@rm -f $(NAME)
	@echo "\e[90m→\e[31m FCleaned!"

.PHONY: FC
re: fclean all

.PHONY: tests
tests: all
	@echo "\e[90m→\e[92m Testing...\e[0m"
	$(CC) -o $(TESTNAME) $(TESTSRC) $(CFLAGS) $(LDFLAGS)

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
