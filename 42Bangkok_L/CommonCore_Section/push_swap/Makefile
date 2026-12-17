NAME = push_swap
BONUS_NAME = checker

# Used by both programs
COMMON_SRCS = init.c \
              operations.c \
              parse.c \
              stack.c \
              sort.c \
              sort_small.c \
              sort_simple.c \
              sort_medium.c \
              sort_complex.c

SRCS = main.c \
       bench.c \
       $(COMMON_SRCS)

BONUS_SRCS = checker_bonus.c \
             $(COMMON_SRCS)

OBJS = $(SRCS:.c=.o)
BONUS_OBJS = $(BONUS_SRCS:.c=.o)
DEPS = $(OBJS:.o=.d) $(BONUS_OBJS:.o=.d)

LIBFT_DIR = libft
LIBFT = $(LIBFT_DIR)/libft.a

CC = cc
CFLAGS = -Wall -Wextra -Werror

all: $(NAME)

$(NAME): $(OBJS) $(LIBFT)
	$(CC) $(CFLAGS) -o $(NAME) $(OBJS) -L$(LIBFT_DIR) -lft

bonus: $(BONUS_NAME)

$(BONUS_NAME): $(BONUS_OBJS) $(LIBFT)
	$(CC) $(CFLAGS) -o $(BONUS_NAME) $(BONUS_OBJS) -L$(LIBFT_DIR) -lft

# Always ask libft's own Makefile, which rebuilds libft.a only if needed.
# push_swap is linked again only if libft.a really changed
$(LIBFT): FORCE
	$(MAKE) -C $(LIBFT_DIR)

FORCE:

%.o: %.c
	$(CC) $(CFLAGS) -MMD -MP -I. -I$(LIBFT_DIR) -c -o $@ $<

clean:
	$(MAKE) -C $(LIBFT_DIR) clean
	rm -f $(OBJS) $(BONUS_OBJS) $(DEPS)

fclean: clean
	$(MAKE) -C $(LIBFT_DIR) fclean
	rm -f $(NAME) $(BONUS_NAME)

re: fclean all

-include $(DEPS)

.PHONY: all bonus clean fclean re FORCE
