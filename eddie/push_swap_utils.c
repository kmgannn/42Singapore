#include "push_swap.h"

int	is_sorted(t_stack *stack)
{
	int	i;

	i = 1;
	while (i < stack->size)
	{
		if (stack->values[i - 1] > stack->values[i])
			return (0);
		i++;
	}
	return (1);
}

void	error(t_ps *ps)
{
	free(ps->a.values);
	free(ps->b.values);
	ft_putstr(2, "Error\n");
	exit(1);
}

int	same_text(const char *first, const char *second)
{
	int	i;

	i = 0;
	while (first[i] && first[i] == second[i])
		i++;
	return (first[i] == second[i]);
}

void	to_ranks(t_ps *ps, int *number)
{
	int	i;
	int	j;

	i = 0;
	while (i < ps->a.size)
	{
		ps->a.values[i] = 0;
		j = 0;
		while (j < ps->a.size)
		{
			if (number[j] < number[i])
				ps->a.values[i] += 1;
			j++;
		}
		i++;
	}
}

void	ft_putstr(int fd, const char *text)
{
	int len;

	len = 0;
	while (text[len])
		len++;
	write(fd, text, len);
}