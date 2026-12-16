/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   ft_print_nbr.c                                     :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: kgan <kgan@student.42singapore.sg>         +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2026/11/29 15:28:25 by kgan              #+#    #+#             */
/*   Updated: 2026/12/04 16:09:21 by kgan             ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "ft_printf.h"

int	ft_print_unsigned(unsigned long n, unsigned int base, int uppercase)
{
	int		count;
	char	*symbols;

	if (uppercase)
		symbols = "0123456789ABCDEF";
	else
		symbols = "0123456789abcdef";
	count = 0;
	if (n >= base)
		count += ft_print_unsigned(n / base, base, uppercase);
	count += ft_print_char(symbols[n % base]);
	return (count);
}

int	ft_print_nbr(long n, int base, int uppercase)
{
	int	count;

	count = 0;
	if (n < 0)
	{
		count += ft_print_char('-');
		n = -n;
	}
	count += ft_print_unsigned((unsigned long)n, base, uppercase);
	return (count);
}
