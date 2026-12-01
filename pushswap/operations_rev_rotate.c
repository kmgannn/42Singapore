#include "push_swap.h"

static void	rev_rotate_one(t_stack *stack)
{
	t_node	*prev;
	t_node	*last;

	if (!stack || stack->size < 2)
		return ;
	prev = NULL;
	last = stack->top;
	while (last->next)
	{
		prev = last;
		last = last->next;
	}
	prev->next = NULL;
	last->next = stack->top;
	stack->top = last;
}

void	rra(t_stack *a, t_ops *ops)
{
	if (!a || a->size < 2)
		return ;
	rev_rotate_one(a);
	ops->rra++;
	ops->total++;
	write(1, "rra\n", 4);
}

void	rrb(t_stack *b, t_ops *ops)
{
	if (!b || b->size < 2)
		return ;
	rev_rotate_one(b);
	ops->rrb++;
	ops->total++;
	write(1, "rrb\n", 4);
}

void	rrr(t_stack *a, t_stack *b, t_ops *ops)
{
	int	can_a;
	int	can_b;

	can_a = (a && a->size >= 2);
	can_b = (b && b->size >= 2);
	if (!can_a && !can_b)
		return ;
	if (can_a)
		rev_rotate_one(a);
	if (can_b)
		rev_rotate_one(b);
	ops->rrr++;
	ops->total++;
	write(1, "rrr\n", 4);
}
