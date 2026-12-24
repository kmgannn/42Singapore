#include "push_swap.h"

static double	disorder(t_stack *a)
{
	long	bad;
	long	total;
	int		i;
	int		j;

	bad = 0;
	i = 0;
	if (a->size < 2)
		return (0.0);
	while (i < a->size)
	{
		j = i + 1;
		while (j < a->size)
		{
			if (a->values[i] > a->values[j])
				bad++;
			j++;
		}
		i++;
	}
	total = (long)a->size * (a->size - 1) / 2;
	return ((double)bad / total);
}

static t_method	select_algo(double disorder)
{
	if (disorder < 0.2)
		return (SIMPLE);
	else if (disorder < 0.5)
		return (MEDIUM);
	return (COMPLEX);
}

int	main(int argc, char **argv)
{
	t_ps		ps;
	t_method	used;
	double		dis;

	parse(&ps, argc, argv);
	dis = disorder(&ps.a);
	used = ps.method;
	if (used == NONE || used == ADAPTIVE)
		used = select_algo(dis);
	if (used == SIMPLE)
		sort_simple(&ps);
	if (used == MEDIUM)
		sort_medium(&ps);
	if (used == COMPLEX)
		sort_complex(&ps);
	free(ps.a.values);
	free(ps.b.values);
	return (0);
}