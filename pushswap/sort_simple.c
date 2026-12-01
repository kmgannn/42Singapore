#include "push_swap.h"

static int	find_min_pos(t_stack *a)
{
	t_node	*curr;
	int		min_val;
	int		min_pos;
	int		pos;

	curr = a->top;
	min_val = curr->value;
	min_pos = 0;
	pos = 0;
	while (curr)
	{
		if (curr->value < min_val)
		{
			min_val = curr->value;
			min_pos = pos;
		}
		curr = curr->next;
		pos++;
	}
	return (min_pos);
}

void	sort_simple(t_stack *a, t_stack *b, t_ops *ops)
{
	int	pos;
	int	steps;

	if (is_sorted(a))
		return ;
	while (a->size > 1)
	{
		pos = find_min_pos(a);
		if (pos <= a->size / 2)
		{
			while (pos-- > 0)
				ra(a, ops);
		}
		else
		{
			steps = a->size - pos;
			while (steps-- > 0)
				rra(a, ops);
		}
		pb(a, b, ops);
	}
	while (b->size > 0)
		pa(a, b, ops);
}
