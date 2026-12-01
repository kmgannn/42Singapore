#include "push_swap.h"

static void	print_two_decimals(double val)
{
	int	whole;
	int	frac;

	if (val < 0.0)
		val = 0.0;
	whole = (int)val;
	frac = (int)((val - (double)whole) * 100.0 + 0.5);
	if (frac >= 100)
	{
		whole++;
		frac -= 100;
	}
	ft_putnbr_fd(whole, 2);
	ft_putstr_fd(".", 2);
	if (frac < 10)
		ft_putstr_fd("0", 2);
	ft_putnbr_fd(frac, 2);
}

static void	print_strategy_info(t_strategy strat)
{
	if (strat == STRAT_SIMPLE)
		ft_putstr_fd("Simple / O(n^2)\n", 2);
	else if (strat == STRAT_MEDIUM)
		ft_putstr_fd("Medium / O(n*sqrt(n))\n", 2);
	else if (strat == STRAT_COMPLEX)
		ft_putstr_fd("Complex / O(n log n)\n", 2);
	else
		ft_putstr_fd("Adaptive\n", 2);
}

static void	print_op_line(const char *label, int count)
{
	ft_putstr_fd("  ", 2);
	ft_putstr_fd((char *)label, 2);
	ft_putstr_fd(": ", 2);
	ft_putnbr_fd(count, 2);
	ft_putstr_fd("\n", 2);
}

void	print_benchmark(t_ops *ops, t_strategy strat, double disorder)
{
	ft_putstr_fd("=== BENCHMARK ===\n", 2);
	ft_putstr_fd("Disorder: ", 2);
	print_two_decimals(disorder);
	ft_putstr_fd("%\n", 2);
	ft_putstr_fd("Strategy: ", 2);
	print_strategy_info(strat);
	ft_putstr_fd("Total ops: ", 2);
	ft_putnbr_fd(ops->total, 2);
	ft_putstr_fd("\n", 2);
	print_op_line("sa", ops->sa);
	print_op_line("sb", ops->sb);
	print_op_line("ss", ops->ss);
	print_op_line("pa", ops->pa);
	print_op_line("pb", ops->pb);
	print_op_line("ra", ops->ra);
	print_op_line("rb", ops->rb);
	print_op_line("rr", ops->rr);
	print_op_line("rra", ops->rra);
	print_op_line("rrb", ops->rrb);
	print_op_line("rrr", ops->rrr);
}
