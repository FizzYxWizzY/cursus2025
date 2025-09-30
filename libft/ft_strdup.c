/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   ft_strdup.c                                        :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: miflury <miflury@student.42lausanne.ch>    +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2025/08/01 14:31:33 by miflury           #+#    #+#             */
/*   Updated: 2025/09/30 02:58:06 by miflury          ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "libft.h"

char	*ft_strdup(const char *s)
{
	int		size;
	int		i;
	char	*cpy;

	size = ft_strlen(s);
	cpy = (char *)malloc(sizeof(char) * (size +1));
	if (cpy == NULL)
		return (NULL);
	i = 0;
	while (i < size)
	{
		*(cpy + i) = *(char *)(s + i);
		++i;
	}
	cpy[i] = '\0';
	return (cpy);
}
