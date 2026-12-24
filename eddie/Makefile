NAME	= push_swap
CC		= cc
CFLAGS	= -Wall -Wextra -Werror
SRCS	= operation.c\
			push_swap_option.c\
			push_swap_output.c\
			push_swap_parse.c\
			push_swap_utils.c\
			push_swap.c\
			sort_simple.c\
			sort_medium.c\
			sort_complex.c

OBJS	= $(SRCS:.c=.o)

all: $(NAME)

$(NAME): $(OBJS)
	$(CC) $(CFLAGS) $(OBJS) -o $(NAME)

%.o: %.c push_swap.h
	$(CC) $(CFLAGS) -c $< -o $@

clean:
	rm -f $(OBJS)

fclean:	clean
	rm -f $(NAME)

re: fclean all

.PHONY: all clean fclean re