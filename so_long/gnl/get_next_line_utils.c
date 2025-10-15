/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   get_next_line_utils.c                              :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: miflury <miflury@student.42lausanne.ch>    +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2025/10/06 23:58:33 by miflury           #+#    #+#             */
/*   Updated: 2025/10/14 00:04:20 by miflury          ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "get_next_line.h"

int	ft_strlens(char *s)
{
	int	i;

	i = 0;
	while (s[i])
		++i;
	return (i);
}

char	*ft_strjoinc(char *s, char c)
{
	int		i;
	char	*res;

	i = 0;
	if (s)
		res = malloc(sizeof(char) * (ft_strlens(s) + 2));
	else
		res = malloc(sizeof(char) * 2);
	if (!res)
		return NULL;
	while (s && s[i])
	{
		res[i] = s[i];
		++i;
	}
	res[i++] = c;
	res[i] = '\0';
	if (s)
		free(s);
	return (res);
}
