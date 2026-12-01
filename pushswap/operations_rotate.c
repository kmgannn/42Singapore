#include "push_swap.h"

static void	rotate_one(t_stack *stack)
{
	t_node	*first;
	t_node	*last;

	if (!stack || stack->size < 2)
		return ;
	first = stack->top;
	stack->top = first->next;
	first->next = NULL;
	last = stack->top;
	while (last->next)
		last = last->next;
	last->next = first;
}

void	ra(t_stack *a, t_ops *ops)
{
	if (!a || a->size < 2)
		return ;
	rotate_one(a);
	ops->ra++;
	ops->total++;
	write(1, "ra\n", 3);
}

void	rb(t_stack *b, t_ops *ops)
{
	if (!b || b->size < 2)
		return ;
	rotate_one(b);
	ops->rb++;
	ops->total++;
	write(1, "rb\n", 3);
}

void	rr(t_stack *a, t_stack *b, t_ops *ops)
{
	int	can_a;
	int	can_b;

	can_a = (a && a->size >= 2);
	can_b = (b && b->size >= 2);
	if (!can_a && !can_b)
		return ;
	if (can_a)
		rotate_one(a);
	if (can_b)
		rotate_one(b);
	ops->rr++;
	ops->total++;
	write(1, "rr\n", 3);
}
