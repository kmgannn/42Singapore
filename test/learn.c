#include <stdio.h>
#include <stdlib.h>

typedef struct s_node   // allows us to create a convenient type name and defining the structure of one node
{
    int             value;
    struct s_node   *next;  // pointer address of the next node
}   t_node; // shorthand name for this structure given

// function of create_node that receives an integer of 'value' that returns a pointer to t_node
t_node *create_node(int value)
{
    t_node *new_node;   // declare a pointer called new_node that stores the addrss of a t_node

    new_node = malloc(sizeof(t_node)); // using sizeof to calculate and allocate sufficient memory to hold one t_node, then store the address of the allocated memory into the pointer

    if (new_node == NULL)
        return (NULL);
    // in case of memory allocation failure, program wouldn't crash
    new_node->value = value;
    new_node->next = NULL;
    return (new_node);
}

void print_stack(t_node *stack)
{
    while (stack != NULL)
    {
        printf("%d\n", stack->value);
        stack = stack->next;
    }
}

void free_stack(t_node *stack)
{
    t_node *temp;

    while (stack != NULL)
    {
        temp = stack->next;
        free(stack);
        stack = temp;
    }
}

// main function
int main(void)
{
    t_node *stack_a;

    stack_a = create_node(5);
    if (stack_a == NULL)
        return (1);

    stack_a->next = create_node(2);
    if (stack_a->next == NULL)
    {
        free_stack(stack_a);
        return (1);
    }

    stack_a->next->next = create_node(8);
    if (stack_a->next->next == NULL)
    {
        free_stack(stack_a);
        return (1);
    }

    print_stack(stack_a);
    free_stack(stack_a);
    return (0);
}
