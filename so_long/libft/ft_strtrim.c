/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   ft_strtrim.c                                       :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: miflury <miflury@student.42lausanne.ch>    +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2025/08/01 14:44:54 by miflury           #+#    #+#             */
/*   Updated: 2025/09/30 02:58:52 by miflury          ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "libft.h"

char	*ft_strtrim(char const *s1, char const *set)
{
	size_t	front;
	size_t	rear;
	char	*str;

	str = 0;
	if (s1 != 0 && set != 0)
	{
		front = 0;
		rear = ft_strlen(s1);
		if (ft_strlen(s1) == 0)
			return (ft_calloc(1, 1));
		while (s1[front] && ft_strchr(set, s1[front]))
			++front;
		while (s1[rear - 1] && ft_strchr(set, s1[rear - 1]) && rear > front)
			--rear;
		str = (char *)malloc(sizeof(char) * (rear - front + 1));
		if (!str)
			return (NULL);
		if (str)
			ft_strlcpy(str, &s1[front], rear - front + 1);
	}
	return (str);
}
