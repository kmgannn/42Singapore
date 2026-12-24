#include "push_swap.h"

static void	swap(t_stack *stack)
{
	int	tmp;

	if (stack->size < 2)
		return ;
	tmp = stack->values[0];
	stack->values[0] = stack->values[1];
	stack->values[1] = tmp;
}

static void push(t_stack *from, t_stack *to)
{
	int i;
	int	j;

	if (from->size < 1)
		return ;
	i = to->size;
	while (i > 0)
	{
		to->values[i] = to->values[i - 1];
		i--;
	}	
	to->values[0] = from->values[0];
	j = 0;
	while (j < from->size - 1)
	{
		from->values[j] = from->values[j + 1]; 
		j++;
	}
	from->size--;
	to->size++;
}

static void rotate(t_stack *stack)
{
	int	tmp;
	int	i;

	if (stack->size < 2)
		return ;
	i = 0;
	tmp = stack->values[0];
	while (i < stack->size - 1)
	{
		stack->values[i] = stack->values[i + 1];
		i++;
	}
	stack->values[stack->size - 1] = tmp;
}

static void	reverse_rotate(t_stack *stack)
{
	int	tmp;
	int	i;

	if (stack->size < 2)
		return ;
	i = stack->size - 1;
	tmp = stack->values[stack->size - 1];
	while (i > 0)
	{
		stack->values[i] = stack->values[i - 1];
		i--;
	}
	stack->values[0] = tmp;
}

void	apply_op(t_ps *ps, t_op op)
{
	if (op < SA || op >= OP_COUNT)
		return ;
	if (op == SA || op == SS)
		swap(&ps->a);
	if (op == SB || op == SS)
		swap(&ps->b);
	if (op == PA)
		push (&ps->b, &ps->a);
	if (op == PB)
		push (&ps->a, &ps->b);
	if (op == RA || op == RR)
		rotate (&ps->a);
	if (op == RB || op == RR)
		rotate (&ps->b);
	if (op == RRA || op == RRR)
		reverse_rotate(&ps->a);
	if (op == RRB || op == RRR)
		reverse_rotate(&ps->b);
	ps->count[op]++;
}