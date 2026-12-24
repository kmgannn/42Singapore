#include "push_swap.h"

static int read_nbr(char **text, int *error)
{
	long	nbr;
	int		sign;

	nbr = 0;
	sign = 1;
	if(**text == '-' || **text == '+')
	{
			if(**text == '-')
				sign = -1;
			(*text)++;
	}
	*error = (**text < '0' || **text > '9');
	while (!*error && **text >= '0' && **text <= '9')
	{
		nbr = nbr * 10 + **text - '0';
		(*text)++;
		*error = (nbr *sign > INT_MAX ||nbr * sign < INT_MIN);
	}
	if (**text && **text != ' ')
		*error = 1;
	return (nbr * sign);
}

static int	has_dup(int *number, int size, int val)
{
	int	i;

	i = 0;
	while (i < size)
	{
		if (number[i] == val)
			return (1);
		i++;
	}
	return (0);
}
static int	read_arg(t_ps *ps, char *text, int *number)
{
	int	found;
	int	error;
	int	val;

	found = 0;
	error = 0;
	while (*text && !error)
	{
		if (*text == ' ')
		{
			text++;
			continue ;
		}
		val = read_nbr(&text, &error);
		if (error || has_dup(number, ps->a.size, val))
			return (0);
		number[ps->a.size] = val;
		ps->a.size++;
		found = 1;
	}
	return (found);
}

static int	read_all(t_ps *ps, int argc, char **argv, int *number)
{
	int	i;
	int	flag;

	i = 1;
	while (i < argc)
	{
		flag = read_option(ps, argv[i]);
		if (flag == -1)
			return (0);
		if (flag == 0 && !read_arg(ps, argv[i], number))
			return (0);
		i++;
	}
	to_ranks(ps, number);
	return (1);
}

void	parse(t_ps *ps, int argc, char **argv)
{
	int	*number;
	int	capacity;
	int	i;
	int	j;
	int	ok;

	*ps = (t_ps){0};
	capacity = 1;
	i = 1;
	while (i < argc)
	{
		j = 0;
		while (argv[i][j])
			j++;
		capacity += j;
		i++;
	}
	number = malloc(capacity * sizeof(int));
	ps->a.values = malloc(capacity * sizeof(int));
	ps->b.values = malloc(capacity * sizeof(int));
	ok = (number && ps->a.values && ps->b.values);
	ok = (ok && read_all(ps, argc, argv, number));
	free(number);
	if (!ok)
		error(ps);
}