LDFLAGS := -lgnet -L../..

.PHONY: all
all:
	@make -C server LDFLAGS="$(LDFLAGS)/.."
	@make -C client LDFLAGS="$(LDFLAGS)/.."

.PHONY: clean
clean:
	@make -C server clean > /dev/null
	@make -C client clean > /dev/null

.PHONY: fclean
fclean: clean
	@find -name "ex_*" -delete

.PHONY: re
re: fclean all
