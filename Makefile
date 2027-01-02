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
INCLUDE  := include

CC       ?= clang
CFLAGS   := -Wall -Wextra -I $(INCLUDE) -MP -MD
LDFLAGS   = -lm

BUILDDIR ?= build

OBJ      := $(patsubst src/%.c,$(BUILDDIR)/%.o,$(SRC))

NAME     ?= libgnet.a
LIBNAME   = gnet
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

ifeq ($(PREFIX),)
    PREFIX := /usr/local
endif

.PHONY: all
all: $(NAME)

$(NAME): $(OBJ)
	@ar rc $(NAME) $(OBJ)

$(BUILDDIR)/%.o: src/%.c
	@mkdir -p $(dir $@)
	@echo "\e[90m→\e[33m Building \"$<\" \e[0m"
	@echo "\e[90m→ Flags:   ($(CFLAGS)) \e[0m"
	@$(CC) $(CFLAGS) -o $@ -c $<
	@echo "\e[90m→\e[36m Done!    \"$@\"\e[0m"

.PHONY: clean
clean:
	@find -name "*.d" -delete
	@rm -f $(OBJ)
	@rm -rf $(BUILDDIR)/
	@echo "\e[90m→\e[31m Cleaned!"

.PHONY: fclean
fclean: clean
	@echo "\e[90m→ Removing \"$(NAME)\""
	@rm -f $(NAME)
	@echo "\e[90m→\e[31m FCleaned! \e[0m"

.PHONY: re
re: fclean all

.PHONY: install
install: $(NAME)
	@echo "\e[90m→\e[33m Installing $(NAME) \e[0m"
	@install -d $(DESTDIR)$(PREFIX)/lib/
	@install -m 644 $(NAME) $(DESTDIR)$(PREFIX)/lib/
	@install -d $(DESTDIR)$(PREFIX)/include/$(LIBNAME)/
	@cp -r $(INCLUDE)/* $(DESTDIR)$(PREFIX)/include/$(LIBNAME)/
	@find $(DESTDIR)$(PREFIX)/include/$(LIBNAME) -type f -name '*.h' -exec chmod 644 {} +
	@echo "\e[90m→\e[36m Done!      $(PREFIX) \e[0m"

.PHONY: tests
tests: $(NAME)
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
