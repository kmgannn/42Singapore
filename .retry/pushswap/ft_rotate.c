void ft_ra(t_node **stack_a)
{
    t_node *first;
    t_node *bottom;

    if (!stack_a || !*stack_a || !(*stack_a)->last)
        return ;
    first = *stack_a;
    bottom = first->last;

    first->last = bottom->last;
    bottom->last = first;
    *stack_a = bottom;

    ft_putendl_fd("ra", 1);
}

int ft_rb()
{}

int ft_rr()
{}
