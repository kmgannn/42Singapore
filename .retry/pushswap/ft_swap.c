# include "pushswap.h" 

void ft_sa(t_node **stack_a)
{
    t_node *first;
    t_node *second;

    // Guard: Need at least 2 nodes to swap
    if (!stack_a || !*stack_a || !(*stack_a)->next)
        return;

    first = *stack_a;          // Node 1 (currently at top)
    second = first->next;      // Node 2 (just below top)

    // Rewire the pointers:
    first->next = second->next; // Node 1 now points to Node 3
    second->next = first;       // Node 2 now points back to Node 1
    *stack_a = second;          // Stack head now points to Node 2
    
    ft_putendl_fd("sa", 1);     // Print the operation as required
}

void ft_sb(t_node **stack_b)
{
    t_node *first;
    t_node *second;

    if (!stack_b || !*stack_b || !(*stack_b)->next)
        return;

    first = *stack_b;
    second = first->next;

    first->next = second->next;
    second->next = first;
    *stack_b = second;
    
    ft_putendl_fd("sb", 1);
}

int ft_ss(t_node **stack_a, t_node **stack_b)
{
    if (!stack_a)
}
