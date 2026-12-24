#include "push_swap.h"

static const char	*op_name(t_op op)
{
	static const char	*names[OP_COUNT] = {"sa", "sb", "ss", "pa", "pb",
		"ra", "rb", "rr", "rra", "rrb", "rrr"};

	return (names[op]);
}

void	do_op(t_ps *ps, t_op op)
{
	apply_op(ps, op);
	ft_putstr(1, op_name(op));
	ft_putstr(1, "\n");
}

void	move_to_top(t_ps *ps, t_stack *stack, int value)
{
	int		i;
	t_op	op;

	i = 0;
	while (stack->values[i] != value)
		i++;
	op = RA;
	if (i > (stack->size / 2))
		op = RRA;
	if (stack == &ps->b)
		op++;
	while (stack->values[0] != value)
		do_op(ps, op);
}
