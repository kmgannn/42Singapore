#ifndef PUSH_SWAP_H
# define PUSH_SWAP_H

# include <limits.h>
# include <stdlib.h>
# include <unistd.h>

typedef struct s_node
{
	int				value;
	int				index;
	struct s_node	*next;
}	t_node;

typedef struct s_stack
{
	t_node	*top;
	int		size;
}	t_stack;

typedef struct s_ops
{
	int	sa;
	int	sb;
	int	ss;
	int	pa;
	int	pb;
	int	ra;
	int	rb;
	int	rr;
	int	rra;
	int	rrb;
	int	rrr;
	int	total;
}	t_ops;

typedef enum e_strategy
{
	STRAT_ADAPTIVE,
	STRAT_SIMPLE,
	STRAT_MEDIUM,
	STRAT_COMPLEX
}	t_strategy;

/* Parsing, indexing, disorder */
int			parse_args(int argc, char **argv, t_stack *a);
void		assign_indices(t_stack *a);
double		compute_disorder(t_stack *a);
int			is_sorted(t_stack *a);

/* Operations */
void		sa(t_stack *a, t_ops *ops);
void		sb(t_stack *b, t_ops *ops);
void		ss(t_stack *a, t_stack *b, t_ops *ops);
void		pa(t_stack *a, t_stack *b, t_ops *ops);
void		pb(t_stack *a, t_stack *b, t_ops *ops);
void		ra(t_stack *a, t_ops *ops);
void		rb(t_stack *b, t_ops *ops);
void		rr(t_stack *a, t_stack *b, t_ops *ops);
void		rra(t_stack *a, t_ops *ops);
void		rrb(t_stack *b, t_ops *ops);
void		rrr(t_stack *a, t_stack *b, t_ops *ops);

/* Strategies */
void		sort_simple(t_stack *a, t_stack *b, t_ops *ops);
void		sort_medium(t_stack *a, t_stack *b, t_ops *ops);
void		sort_complex(t_stack *a, t_stack *b, t_ops *ops);
void		sort_adaptive(t_stack *a, t_stack *b, t_ops *ops, double disorder);

/* Benchmark & utilities */
void		print_benchmark(t_ops *ops, t_strategy strat, double disorder);
void		error_exit(t_stack *a, t_stack *b);
void		free_stack(t_stack *stack);
int			ft_strcmp(const char *s1, const char *s2);
void		ft_putstr_fd(char *s, int fd);
void		ft_putnbr_fd(int n, int fd);

#endif