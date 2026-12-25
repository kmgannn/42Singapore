|5| -> |2| -> |8| -> |NULL|

t_node node; // variable called node created

node.value = 5;
node.next = NULL;

t_node *node; // declared pointer called node that stores the address of a t_node

node = malloc(sizeof(t_node)); 
// calculate memory required using sizeof 
// allocate sufficient reserve enough memory to hold one t_node using malloc
// store address of allocated memory into the pointer

access node's contents using -> 
node.value when node is a normal struct variable
node->value when node is a POINTER to a struct

