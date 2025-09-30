/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   ft_memmove.c                                       :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: miflury <miflury@student.42lausanne.ch>    +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2025/08/01 13:58:09 by miflury           #+#    #+#             */
/*   Updated: 2025/09/30 02:57:27 by miflury          ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "libft.h"

void	*ft_memmove(void *dst, const void *src, size_t n)
{
	char	*ptsrc;
	char	*ptdst;

	ptdst = (char *)dst;
	ptsrc = (char *)src;
	if ((ptsrc == NULL) && (ptdst == NULL))
		return (NULL);
	if ((ptsrc < ptdst) && (ptdst < ptsrc + n))
	{
		ptdst += n;
		ptsrc += n;
		while (n)
		{
			*--ptdst = *--ptsrc;
			--n;
		}
	}
	else
	{
		while (n--)
			*ptdst++ = *ptsrc++;
	}
	return (dst);
}
