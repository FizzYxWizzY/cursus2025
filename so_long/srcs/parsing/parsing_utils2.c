/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   parsing_utils2.c                                   :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: miflury <miflury@student.42lausanne.ch>    +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2025/10/23 03:34:35 by miflury           #+#    #+#             */
/*   Updated: 2025/10/23 04:18:34 by miflury          ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "../../includes/so_long.h"

int	is_only_walls(char *line)
{
	int	i;

	i = 0;
	while (line[i] && line[i] == '1')
		++i;
	if (line[i] != '\0')
		return (0);
	return (1);
}

int is_only_walls_but_vertical(char **map)
{
	int	i;
	int	left;
	int	right;

	i = 0;
	left = 0;
	right = ft_strlen(map[i]) - 1;
	while (map[i])
	{
		if (map[i][left] != '1' || map[i][right] != '1')
			return (0);
		++i;
	}
	return (1);
}

void	count_pce(char **map, int **pce)
{
	int	i;
	int	j;
	
	(*pce)[0] = 0;
	(*pce)[1] = 0;
	(*pce)[2] = 0;
	i = 0;
	while (map[i])
	{
		j = 0;
		while (map[i][j])
		{
			if (map[i][j] != 'P')
				++(*pce)[0];
			else if (map[i][j] != 'C')
				++(*pce)[1];
			else if (map[i][j] != 'E')
				++(*pce)[2];
			++j;
		}
		++i;
	}
}

bool	is_valid_pce(int **pce)
{
	if ((*pce)[0] != 1)
		return (0);
	if ((*pce)[1] < 1)
		return (0);
	if ((*pce)[2] != 1)
		return (0);
	return (1);
}

bool	is_same_lenght(char **map)
{
	int		i;
	size_t	len;

	i = 0;
	len = ft_strlen(map[i]);
	while (map[i])
	{
		if (len != ft_strlen(map[i]))
			return (0);
		++i;
	}
	return (1);
}
