/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   ft_split.c                                         :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: miflury <miflury@student.42lausanne.ch>    +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2025/08/01 14:27:51 by miflury           #+#    #+#             */
/*   Updated: 2025/10/04 15:30:30 by miflury          ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "libft.h"

static unsigned int	ft_wcount(char const *s, char c)
{
	unsigned int	i;
	unsigned int	count;

	if (!s[0])
		return (0);
	i = 0;
	while (s[i] && s[i] == c)
		i++;
	count = 0;
	while (s[i])
	{
		if (s[i] == c)
		{
			count++;
			while (s[i] && s[i] == c)
				i++;
			continue ;
		}
		i++;
	}
	if (s[i - 1] != c)
		count++;
	return (count);
}

static void	ft_get_row(char **str, unsigned int *strlen, char c)
{
	unsigned int	i;

	*str += *strlen;
	*strlen = 0;
	i = 0;
	while (**str && **str == c)
		(*str)++;
	while ((*str)[i])
	{
		if ((*str)[i] == c)
			return ;
		(*strlen)++;
		i++;
	}
}

static char	**ft_free_all(char **tab)
{
	unsigned int	i;

	i = 0;
	while (tab[i])
	{
		free(tab[i]);
		i++;
	}
	free(tab);
	return (NULL);
}

char	**ft_split(char const *s, char c)
{
	char			**tab;
	char			*str;
	unsigned int	i;
	unsigned int	strlen;

	tab = ft_calloc(sizeof(char *), (ft_wcount(s, c) + 1));
	if (!tab)
		return (NULL);
	str = (char *)s;
	strlen = 0;
	i = 0;
	while (i < ft_wcount(s, c))
	{
		ft_get_row(&str, &strlen, c);
		tab[i] = ft_calloc(sizeof(char), (strlen + 1));
		if (tab[i] == NULL)
			return (ft_free_all(tab));
		ft_strlcpy(tab[i], str, strlen + 1);
		i++;
	}
	tab[i] = NULL;
	return (tab);
}
