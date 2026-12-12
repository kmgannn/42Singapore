#include "printf.h"

int printunsigned(unsigned int n)
{
    int char_counter;

    char_counter = 0;
    if (n >= 10)
    {
        char_counter += printunsigned(n / 10);
    }
    char_counter += printchar((n % 10) + '0');
    return (char_counter);
}

int printnbr(int n)
{
	int char_counter = 0;
	if (n == -2147483648)
		return (write(1, "-2147483648", 11));
	if (n < 0)
	{
		char_counter += printchar('-');
		n = -n;
	}
	char_counter += printunsigned(n);
	return (char_counter);
}

int printhex(unsigned int n, char *base)
{
    int char_counter;

    char_counter = 0;
    if (n >= 16)
    {
        char_counter += printhex(n / 16, base);
    }
    char_counter += printchar(base[n % 16]);
    return (char_counter);
}
