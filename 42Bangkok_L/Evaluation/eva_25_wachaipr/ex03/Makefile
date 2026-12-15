NAME = ft_hexdump
CC = cc
CFLAGS = -Wall -Wextra -Werror

SRCS = main.c print.c ft_hexdump.c ft_hexdump_utils.c ft_error.c
OBJS = $(SRCS:.c=.o)

all: $(NAME)

$(NAME): $(OBJS)
	$(CC) $(CFLAGS) $(OBJS) -o $(NAME)

%.o: %.c
	$(CC) $(CFLAGS) -c $< -o $@

clean:
	rm -f $(OBJS)

fclean: clean
	rm -f $(NAME)

re: fclean all

.PHONY: all clean fclean re
