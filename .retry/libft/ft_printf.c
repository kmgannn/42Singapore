/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   ft_printf.c                                        :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: kgan <kgan@student.42singapore.sg>         +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2026/11/29 15:28:25 by kgan              #+#    #+#             */
/*   Updated: 2026/12/04 16:09:21 by kgan             ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "ft_printf.h"
#include <stdarg.h>

static int	ft_handle_spec(char c, va_list *args)
{
	if (c == 'c')
		return (ft_print_char(va_arg(*args, int)));
	else if (c == 's')
		return (ft_print_str(va_arg(*args, char *)));
	else if (c == 'p')
		return (ft_print_ptr(va_arg(*args, void *)));
	else if (c == 'd' || c == 'i')
		return (ft_print_nbr((long)va_arg(*args, int), 10, 0));
	else if (c == 'u')
		return (ft_print_nbr(va_arg(*args, unsigned int), 10, 0));
	else if (c == 'x')
		return (ft_print_nbr(va_arg(*args, unsigned int), 16, 0));
	else if (c == 'X')
		return (ft_print_nbr(va_arg(*args, unsigned int), 16, 1));
	else if (c == '%')
		return (ft_print_char('%'));
	return (0);
}

int	ft_printf(const char *format, ...)
{
	va_list	args;
	int		counter;

	if (!format)
		return (-1);
	va_start(args, format);
	counter = 0;
	while (*format)
	{
		if (*format == '%')
		{
			format++;
			counter += ft_handle_spec(*format, &args);
		}
		else
			counter += ft_print_char(*format);
		format++;
	}
	va_end(args);
	return (counter);
}
