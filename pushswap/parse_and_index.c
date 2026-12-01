#include "push_swap.h"

static int	is_space(char c)
{
	return (c == ' ' || c == '\t' || c == '\n'
		|| c == '\r' || c == '\v' || c == '\f');
}

static int	parse_single_int(const char *str, int *out)
{
	long	val;
	int		sign;
	int		i;

	i = 0;
	sign = 1;
	val = 0;
	if (str[i] == '+' || str[i] == '-')
	{
		if (str[i] == '-')
			sign = -1;
		i++;
	}
	if (!str[i])
		return (0);
	while (str[i])
	{
		if (str[i] < '0' || str[i] > '9')
			return (0);
		val = val * 10 + (str[i] - '0');
		if ((sign == 1 && val > INT_MAX)
			|| (sign == -1 && -val < INT_MIN))
			return (0);
		i++;
	}
	*out = (int)(val * sign);
	return (1);
}

static int	has_duplicate(t_stack *a, int value)
{
	t_node	*curr;

	curr = a->top;
	while (curr)
	{
		if (curr->value == value)
			return (1);
		curr = curr->next;
	}
	return (0);
}

static void	append_node(t_stack *a, int value)
{
	t_node	*node;
	t_node	*last;

	node = malloc(sizeof(t_node));
	if (!node)
		error_exit(a, NULL);
	node->value = value;
	node->index = -1;
	node->next = NULL;
	if (!a->top)
		a->top = node;
	else
	{
		last = a->top;
		while (last->next)
			last = last->next;
		last->next = node;
	}
	a->size++;
}

static void	process_token(t_stack *a, const char *tok)
{
	int	val;

	if (!parse_single_int(tok, &val) || has_duplicate(a, val))
		error_exit(a, NULL);
	append_node(a, val);
}

int	parse_args(int argc, char **argv, t_stack *a)
{
	int		i;
	int		j;
	char	buf[256];
	int		k;

	i = 0;
	while (i < argc)
	{
		j = 0;
		while (argv[i][j])
		{
			while (argv[i][j] && is_space(argv[i][j]))
				j++;
			if (!argv[i][j])
				break ;
			k = 0;
			while (argv[i][j] && !is_space(argv[i][j]) && k < 255)
				buf[k++] = argv[i][j++];
			buf[k] = '\0';
			process_token(a, buf);
		}
		i++;
	}
	return (a->size);
}

void	assign_indices(t_stack *a)
{
	t_node	*curr;
	t_node	*cmp;
	int		smaller_count;

	curr = a->top;
	while (curr)
	{
		smaller_count = 0;
		cmp = a->top;
		while (cmp)
		{
			if (cmp->value < curr->value)
				smaller_count++;
			cmp = cmp->next;
		}
		curr->index = smaller_count;
		curr = curr->next;
	}
}

double	compute_disorder(t_stack *a)
{
	t_node	*outer;
	t_node	*inner;
	long	inversions;
	long	total_pairs;

	if (!a || a->size < 2)
		return (0.0);
	inversions = 0;
	outer = a->top;
	while (outer)
	{
		inner = outer->next;
		while (inner)
		{
			if (outer->value > inner->value)
				inversions++;
			inner = inner->next;
		}
		outer = outer->next;
	}
	total_pairs = (long)a->size * (long)(a->size - 1) / 2;
	return ((double)inversions * 100.0 / (double)total_pairs);
}

int	is_sorted(t_stack *a)
{
	t_node	*curr;

	if (!a || a->size < 2)
		return (1);
	curr = a->top;
	while (curr->next)
	{
		if (curr->value > curr->next->value)
			return (0);
		curr = curr->next;
	}
	return (1);
}
