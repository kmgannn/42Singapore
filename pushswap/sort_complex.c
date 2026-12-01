#include "push_swap.h"

static int	get_max_bits(int max_index)
{
	int	bits;

	bits = 0;
	while ((max_index >> bits) != 0)
		bits++;
	return (bits);
}

void	sort_complex(t_stack *a, t_stack *b, t_ops *ops)
{
	int	max_bits;
	int	bit;
	int	i;
	int	initial_size;

	if (is_sorted(a) || a->size < 2)
		return ;
	initial_size = a->size;
	max_bits = get_max_bits(initial_size - 1);
	bit = 0;
	while (bit < max_bits)
	{
		i = 0;
		while (i < initial_size)
		{
			if (((a->top->index >> bit) & 1) == 0)
				pb(a, b, ops);
			else
				ra(a, ops);
			i++;
		}
		while (b->size > 0)
			pa(a, b, ops);
		bit++;
	}
}
