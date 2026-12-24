#include "push_swap.h"

void	sort_simple(t_ps *ps)
{
	int	min;

	min = 0;
	while (!is_sorted(&ps->a))
	{
		move_to_top(ps, &ps->a, min);
		if (!is_sorted(&ps->a))
			do_op(ps, PB);
		min++;
	}
	while (ps->b.size > 0)
		do_op(ps, PA);
}