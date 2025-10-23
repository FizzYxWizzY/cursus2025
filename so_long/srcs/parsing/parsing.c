/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   parsing.c                                          :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: miflury <miflury@student.42lausanne.ch>    +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2025/10/23 00:27:21 by miflury           #+#    #+#             */
/*   Updated: 2025/10/23 04:22:29 by miflury          ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "../../includes/so_long.h"



char	**parsing(char *path)
{
	char	**map;
	int		count;
	int		pce[3];

	if (!is_valid_path(path))
		return (NULL);
	count = count_lines(path);
	if (count < 3)
		return (NULL);
	map = malloc((count + 1) * sizeof(char *));
	if (!map)
		return (NULL);
	copy_map(&map, path);
	count_pce(map, (int **)pce);
	if (!is_valid_chars(map) || !is_valid_pce((int **)pce)
		|| !is_only_walls(map[0]) || !is_only_walls(map[count - 1])
		|| !is_same_lenght(map) || !is_only_walls_but_vertical(map))
	{
		free_tab(map);
		return (NULL);
	}
	int i = 0;
	while (map[i])
	{
		printf("map: \'%s\'\n",  map[i]);
		++i;
	}
	return (map);
}
