#ifndef PRINTF_H
# define PRINT_H

# include <stdarg.h>
# include <unistd.h>
# include <stdlib.h>

int     printf(const char *format, ...);
int     printchar(char c);
int     printstr(char *s);
int     printnbr(long n, int base, int uppercase);
int     ft_print_unsigned(unsigned long long n, unsigned int base, int uppercase);
int     ft_print_ptr(void *ptr);

#endif