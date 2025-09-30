/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   ft_print_diuxx.c                                   :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: miflury <miflury@student.42lausanne.ch>    +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2025/08/12 20:41:11 by miflury           #+#    #+#             */
/*   Updated: 2025/09/30 02:41:16 by miflury          ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "../includes/ft_printf.h"

static int	ft_nbr(int n)
{
	int	count;

	count = 0;
	if (n == -2147483648)
		count += ft_print_s("-2147483648");
	else if (n < 0)
	{
		count += ft_print_c('-');
		n = n * -1;
		count += ft_nbr(n);
	}
	else
	{
		if (n >= 10)
		{
			count += ft_nbr(n / 10);
			count += ft_nbr(n % 10);
		}
		else
			count += ft_print_c(n + 48);
	}
	return (count);
}

int	ft_print_di(int n)
{
	int	count;

	count = 0;
	count += ft_nbr(n);
	return (count);
}

int	ft_print_u(unsigned int n)
{
	int	count;

	count = 0;
	if (n >= 10)
	{
		count += ft_nbr(n / 10);
		count += ft_nbr(n % 10);
	}
	else
			count += ft_print_c(n + 48);
	return (count);
}

static int	ft_hex(unsigned int n, char *hexset)
{
	int	count;

	count = 0;
	if (n >= 16)
	{
		count += ft_hex(n / 16, hexset);
		count += ft_hex(n % 16, hexset);
	}
	else
		count += ft_print_c(hexset[n]);
	return (count);
}

int	ft_print_x(unsigned int n, const char type)
{
	char	*hexset;

	if (type == 'x')
		hexset = "0123456789abcdef";
	if (type == 'X')
		hexset = "0123456789ABCDEF";
	return (ft_hex(n, hexset));
}
