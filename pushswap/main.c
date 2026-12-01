#include "push_swap.h"

static t_strategy	parse_options(int argc, char **argv, int *start_idx, int *bench)
{
	t_strategy	strat;
	int			i;

	strat = STRAT_ADAPTIVE;
	*bench = 0;
	i = 1;
	while (i < argc)
	{
		if (ft_strcmp(argv[i], "--simple") == 0)
			strat = STRAT_SIMPLE;
		else if (ft_strcmp(argv[i], "--medium") == 0)
			strat = STRAT_MEDIUM;
		else if (ft_strcmp(argv[i], "--complex") == 0)
			strat = STRAT_COMPLEX;
		else if (ft_strcmp(argv[i], "--bench") == 0)
			*bench = 1;
		else
			break ;
		i++;
	}
	*start_idx = i;
	return (strat);
}

static void	dispatch_sort(t_stack *a, t_stack *b, t_ops *ops,
		t_strategy strat, double disorder)
{
	if (strat == STRAT_SIMPLE)
		sort_simple(a, b, ops);
	else if (strat == STRAT_MEDIUM)
		sort_medium(a, b, ops);
	else if (strat == STRAT_COMPLEX)
		sort_complex(a, b, ops);
	else
		sort_adaptive(a, b, ops, disorder);
}

int	main(int argc, char **argv)
{
	t_stack		a;
	t_stack		b;
	t_ops		ops;
	t_strategy	strat;
	int			bench;
	int			start_idx;
	double		disorder;

	a.top = NULL;
	a.size = 0;
	b.top = NULL;
	b.size = 0;
	ops = (t_ops){0};
	strat = parse_options(argc, argv, &start_idx, &bench);
	if (start_idx >= argc)
		return (0);
	parse_args(argc - start_idx, argv + start_idx, &a);
	assign_indices(&a);
	disorder = compute_disorder(&a);
	dispatch_sort(&a, &b, &ops, strat, disorder);
	if (bench)
		print_benchmark(&ops, strat, disorder);
	free_stack(&a);
	free_stack(&b);
	return (0);
}
