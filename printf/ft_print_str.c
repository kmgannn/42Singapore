/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   ft_print_str.c                                     :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: kgan <kgan@student.42singapore.sg>         +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2026/11/29 15:28:25 by kgan              #+#    #+#             */
/*   Updated: 2026/11/29 15:28:25 by kgan             ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "ft_printf.h"

int ft_print_str(char *s)
{
    int count;

    if (!s)
        return (ft_print_str("(null)")); 
    count = 0;
    while (s[count])
    {
        ft_print_char(s[count]);
        count++;
    }
    return (count); 
}
