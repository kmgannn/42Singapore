#include "push_swap.h"

static int	calc_chunk_size(int n)
{
	int	root;

	root = 1;
	while (root * root < n)
		root++;
	if (root < 1)
		return (1);
	return (root);
}

static int	find_max_index_pos(t_stack *b)
{
	t_node	*curr;
	int		max_idx;
	int		max_pos;
	int		pos;

	curr = b->top;
	max_idx = curr->index;
	max_pos = 0;
	pos = 0;
	while (curr)
	{
		if (curr->index > max_idx)
		{
			max_idx = curr->index;
			max_pos = pos;
		}
		curr = curr->next;
		pos++;
	}
	return (max_pos);
}

static void	push_chunks_to_b(t_stack *a, t_stack *b, t_ops *ops, int chunk)
{
	int	pushed;
	int	limit;

	pushed = 0;
	limit = chunk;
	while (a->size > 0)
	{
		if (a->top->index < limit)
		{
			pb(a, b, ops);
			if (b->size > 1 && b->top->index < limit - (chunk / 2))
				rb(b, ops);
			pushed++;
			if (pushed >= limit)
				limit += chunk;
		}
		else
			ra(a, ops);
	}
}

void	sort_medium(t_stack *a, t_stack *b, t_ops *ops)
{
	int	chunk;
	int	pos;
	int	steps;

	if (is_sorted(a))
		return ;
	chunk = calc_chunk_size(a->size);
	push_chunks_to_b(a, b, ops, chunk);
	while (b->size > 0)
	{
		pos = find_max_index_pos(b);
		if (pos <= b->size / 2)
		{
			while (pos-- > 0)
				rb(b, ops);
		}
		else
		{
			steps = b->size - pos;
			while (steps-- > 0)
				rrb(b, ops);
		}
		pa(a, b, ops);
	}
}
