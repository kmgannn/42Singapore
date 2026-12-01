/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   ft_print_ptr.c                                     :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: kgan <kgan@student.42singapore.sg>         +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2026/11/29 15:28:25 by kgan              #+#    #+#             */
/*   Updated: 2026/11/29 15:28:25 by kgan             ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "ft_printf.h"

int ft_print_ptr(void *ptr)
{
    unsigned long long addr;
    int                count;

    if (!ptr)
        return (ft_print_str("(nil)"));
    addr = (unsigned long long)ptr;
    count = ft_print_str("0x");
    count += ft_print_unsigned(addr, 16, 0);
    return (count);
}
