#include "printf.h"

int ft_puthex(unsigned int n, char *base)
{
    int char_counter;

    char_counter = 0;
    if (n >= 16)
    {
        char_counter += ft_puthex(n / 16, base);
    }
    char_counter += printchar(base[n % 16]);
    return (char_counter);
}

