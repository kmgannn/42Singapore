#include "printf.h"

int printstr(const char *s)
{
	int char_counter = 0;
	while (*s)
	{
		printchar(*s);
		s++;
		char_counter++;
	}
	return (char_counter);
}
