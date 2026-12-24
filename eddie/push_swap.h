#ifndef PUSH_SWAP_H
# define PUSH_SWAP_H

# include <stdlib.h>
# include <unistd.h>
# include <limits.h>

typedef struct s_stack
{
	int	*values;
	int	size;
}	t_stack;

typedef enum e_method
{
	NONE,
	SIMPLE,
	MEDIUM,
	COMPLEX,
	ADAPTIVE
}	t_method;

typedef enum e_op
{
	SA,
	SB,
	SS,
	PA,
	PB,
	RA,
	RB,
	RR,
	RRA,
	RRB,
	RRR,
	OP_COUNT
}	t_op;

typedef struct s_ps
{
	t_stack		a;
	t_stack		b;
	int			count[OP_COUNT];
	int			bench;
	t_method	method;
}	t_ps;

void	apply_op(t_ps *ps, t_op op);
int		is_sorted(t_stack *stack);
void	error(t_ps *ps);
void	ft_putstr(int fd, const char *text);
int		same_text(const char *first, const char *second);
int		read_option(t_ps *ps, char *text);
void	to_ranks(t_ps *ps, int *number);
void	parse(t_ps *ps, int ac, char **av);
void	do_op(t_ps *ps, t_op op);
void	move_to_top(t_ps *ps, t_stack *stack, int value);
void	sort_simple(t_ps *ps);
void	sort_medium(t_ps *ps);
void	sort_complex(t_ps *ps);

#endif
