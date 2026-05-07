/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   parsing.c                                          :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: miflury <miflury@student.42lausanne.ch>    +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2025/10/23 00:27:21 by miflury           #+#    #+#             */
/*   Updated: 2026/05/07 13:54:47 by miflury          ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "../../includes/so_long.h"

void	find_start(char **map, int *xy)
{
	xy[1] = 0;
	while (map[xy[1]])
	{
		xy[0] = 0;
		while (map[xy[1]][xy[0]])
		{
			if (map[xy[1]][xy[0]] == 'P')
				return ;
			++xy[0];
		}
		++xy[1];
	}
}

void	floodfill(char **map, int x, int y, int *pce)
{
	if (map[y][x] == '1')
		return ;
	else if (map[y][x] == 'P')
		--pce[0];
	else if (map[y][x] == 'C')
		--pce[1];
	else if (map[y][x] == 'E')
		--pce[2];
	map[y][x] = '1';
	floodfill(map, x + 1, y, pce);
	floodfill(map, x - 1, y, pce);
	floodfill(map, x, y + 1, pce);
	floodfill(map, x, y - 1, pce);
}

void	check_map_conditions_part_1(char **map, int count, int *pce)
{
	if (!map[0])
		return (free(map), error("Error: invalid map.\n"));
	if (!is_same_lenght(map))
		return (free_tab(map), error("Error:lines len not the same\n"));
	if (!is_only_walls(map[0]) || !is_only_walls(map[count - 1]))
		return (free_tab(map),
			error("Error: first/last line is not only walls.\n"));
	if (!is_only_walls_but_vertical(map))
		return (free_tab(map),
			error("not all lines start/finish with walls.\n"));
	if (!is_valid_chars(map))
		return (free_tab(map), error("Error: invalid char in map.\n"));
	count_pce(map, (int *)pce);
	if (!is_valid_pce((int *)pce))
		return (free_tab(map), error("Error: invalid amount of P,C,E.\n"));
}

char	**parsing(char *path)
{
	char	**map;
	char	**map_copy;
	int		count;
	int		pce[3];
	int		start_xy[2];

	map_copy = NULL;
	if (!is_valid_path(path))
		error("Error: invalid path.\n");
	count = count_lines(path);
	if (count < 3)
		error("Error: invalid map.\n");
	map = malloc(sizeof(char *) * (count + 1));
	copy_map(map, path);
	check_map_conditions_part_1(map, count, (int *)pce);
	map_copy = malloc(sizeof(char *) * (count + 1));
	copy_map(map_copy, path);
	find_start(map_copy, (int *)start_xy);
	floodfill(map_copy, start_xy[0], start_xy[1], (int *)pce);
	if (pce[0] != 0 || pce[1] != 0 || pce[2] != 0)
		return (free_tab(map), free_tab(map_copy),
			error("floodfill didnt reach everything.\n"), NULL);
	free_tab(map_copy);
	return (map);
}
