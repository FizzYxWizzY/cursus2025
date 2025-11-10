/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   ft_print_csp.c                                     :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: miflury <miflury@student.42lausanne.ch>    +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2025/08/12 20:19:35 by miflury           #+#    #+#             */
/*   Updated: 2025/11/09 13:56:10 by miflury          ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "../includes/ft_printf.h"

int	ft_print_c(char c)
{
	write(1, &c, 1);
	return (1);
}

int	ft_print_s(char *str)
{
	int		i;

	i = 0;
	if (!str)
	{
		ft_print_s("(null)");
		return (6);
	}
	while (str[i])
	{
		ft_print_c(str[i++]);
	}
	return (i);
}

static int	ft_ptr(uintptr_t n)
{
	char	*hexset;
	int		count;

	hexset = "0123456789abcdef";
	count = 0;
	if (n >= 16)
	{
		count += ft_ptr(n / 16);
		count += ft_ptr(n % 16);
	}
	else
		count += ft_print_c(hexset[n]);
	return (count);
}

int	ft_print_p(uintptr_t addr)
{
	int	count;

	if (!addr)
	{
		count = ft_print_s("(nil)");
		return (count);
	}
	count = 0;
	count += ft_print_s("0x");
	count += ft_ptr(addr);
	return (count);
}
