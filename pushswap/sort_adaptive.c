#include "push_swap.h"

void	sort_adaptive(t_stack *a, t_stack *b, t_ops *ops, double disorder)
{
	if (is_sorted(a) || a->size < 2)
		return ;
	if (a->size <= 10 || disorder < 15.0)
		sort_simple(a, b, ops);
	else if (disorder < 50.0)
		sort_medium(a, b, ops);
	else
		sort_complex(a, b, ops);
}
