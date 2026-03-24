/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   pipex_utils.c                                      :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: miflury <miflury@student.42lausanne.ch>    +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2026/02/17 14:07:40 by miflury           #+#    #+#             */
/*   Updated: 2026/03/24 11:58:12 by miflury          ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "pipex.h"

void	error(char *msg)
{
	write(2, msg, ft_strlen(msg));
	exit(1);
}

char	*free_tab(char **tab)
{
	int	i;

	i = 0;
	if (!tab)
		return (NULL);
	while (tab[i])
		free(tab[i++]);
	free(tab);
	return (NULL);
}

int	isonly_dot_slash_space(char *argv)
{
	int	i;

	i = 0;
	while (argv[i] == '.' || argv[i] == '/' || argv[i] == ' ')
		i++;
	if (argv[i])
		return (0);
	return (1);
}

int	isempty(char *arg)
{
	if (arg[0])
		return (0);
	return (1);
}
