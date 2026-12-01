NAME		= push_swap
CC			= cc
CFLAGS		= -Wall -Wextra -Werror

SRCS		= main.c parse_and_index.c operations_swap.c operations_push.c operations_rotate.c operations_rev_rotate.c sort_simple.c sort_medium.c sort_complex.c sort_adaptive.c bench.c utils.c

OBJS		= $(SRCS:.c=.o)

all: $(NAME)

$(NAME): $(OBJS)
	$(CC) $(CFLAGS) $(OBJS) -o $(NAME)

%.o: %.c push_swap.h
	$(CC) $(CFLAGS) -c $< -o $@

clean:
	rm -f $(OBJS)

fclean: clean
	rm -f $(NAME)

re: fclean all

.PHONY: all clean fclean re