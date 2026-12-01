#include "push_swap.h"

void	pa(t_stack *a, t_stack *b, t_ops *ops)
{
	t_node	*tmp;

	if (!b || b->size == 0)
		return ;
	tmp = b->top;
	b->top = b->top->next;
	b->size--;
	tmp->next = a->top;
	a->top = tmp;
	a->size++;
	ops->pa++;
	ops->total++;
	write(1, "pa\n", 3);
}

void	pb(t_stack *a, t_stack *b, t_ops *ops)
{
	t_node	*tmp;

	if (!a || a->size == 0)
		return ;
	tmp = a->top;
	a->top = a->top->next;
	a->size--;
	tmp->next = b->top;
	b->top = tmp;
	b->size++;
	ops->pb++;
	ops->total++;
	write(1, "pb\n", 3);
}
