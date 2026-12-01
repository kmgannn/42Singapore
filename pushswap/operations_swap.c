#include "push_swap.h"

static void	swap_one(t_stack *stack)
{
	t_node	*first;
	t_node	*second;

	if (!stack || stack->size < 2)
		return ;
	first = stack->top;
	second = first->next;
	first->next = second->next;
	second->next = first;
	stack->top = second;
}

void	sa(t_stack *a, t_ops *ops)
{
	if (!a || a->size < 2)
		return ;
	swap_one(a);
	ops->sa++;
	ops->total++;
	write(1, "sa\n", 3);
}

void	sb(t_stack *b, t_ops *ops)
{
	if (!b || b->size < 2)
		return ;
	swap_one(b);
	ops->sb++;
	ops->total++;
	write(1, "sb\n", 3);
}

void	ss(t_stack *a, t_stack *b, t_ops *ops)
{
	int	can_a;
	int	can_b;

	can_a = (a && a->size >= 2);
	can_b = (b && b->size >= 2);
	if (!can_a && !can_b)
		return ;
	if (can_a)
		swap_one(a);
	if (can_b)
		swap_one(b);
	ops->ss++;
	ops->total++;
	write(1, "ss\n", 3);
}
