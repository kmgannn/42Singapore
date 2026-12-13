
#include "ft_printf.h"
#include <stdarg.h>

static

int ft_printf(const char *format, ...)
{
    va_list args;
    int     char_counter;

    if (!format)
        return (-1);
    va_start(args, format);
    char_counter = 0;
    while (*format)
    {
        if (*format == '%')
        {
            format++; // Move past '%'
            if (*format == 'c')
                char_counter += ft_print_char(va_arg(args, int));
            else if (*format == 's')
                char_counter += ft_print_str(va_arg(args, char *));
            else if (*format == 'p')
                char_counter += ft_print_ptr(va_arg(args, void *));
            else if (*format == 'd' || *format == 'i')
                char_counter += ft_print_nbr((long)va_arg(args, int), 10, 0);
            else if (*format == 'u')
                char_counter += ft_print_unsigned(va_arg(args, unsigned int), 10, 0);
            else if (*format == 'x')
                char_counter += ft_print_unsigned(va_arg(args, unsigned int), 16, 0);
            else if (*format == 'X')
                char_counter += ft_print_unsigned(va_arg(args, unsigned int), 16, 1);
            else if (*format == '%')
                char_counter += ft_print_char('%');
        }
        else
        {
            char_counter += ft_print_char(*format); // Or ft_print_char(*format)
        }
        format++;
    }
    va_end(args);
    return (char_counter);
}