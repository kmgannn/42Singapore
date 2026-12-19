# include <stdlib.h>
# include <unistd.h>

typedef struct s_node 
{
    int             value; // Holds the actual number passed in CLI
    int             index; // Used later for rank/sorting
    struct s_node   *next; // Points to the next node down the stack
    struct s_node   *prev; // Points to the previous node up the stack
}               t_node;