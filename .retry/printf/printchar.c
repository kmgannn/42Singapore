#include "printf.h"

int printchar(char c)
{
	write(1, &c, 1);
}

// char 'c' is mailbox, and &c is the mailbox address
// goes to &c, see the character value inside and print to terminal
// calling printchar('H') -> c holds 'H' and outputs 'H'
