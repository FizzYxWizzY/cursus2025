/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   parsing_utils1.c                                   :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: miflury <miflury@student.42lausanne.ch>    +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2025/10/23 03:33:04 by miflury           #+#    #+#             */
/*   Updated: 2026/05/07 13:55:08 by miflury          ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "../../includes/so_long.h"

void	free_tab(char **tab)
{
	int	i;

	i = 0;
	while (tab[i])
	{
		free(tab[i]);
		++i;
	}
	free(tab);
}

int	count_lines(char *path)
{
	int		count;
	char	*line;
	int		fd;

	count = 0;
	line = NULL;
	fd = open(path, O_RDONLY);
	if (fd == -1)
		return (-1);
	line = get_next_line(fd);
	while (line != NULL)
	{
		++count;
		free(line);
		line = get_next_line(fd);
	}
	close(fd);
	return (count);
}

bool	is_valid_path(char *path)
{
	char	*ext;
	int		fd;

	ext = ft_strrchr(path, '.');
	if (ext == NULL)
		return (0);
	if (ft_strncmp(ext, ".ber", 69) != 0)
		return (0);
	fd = open(path, O_RDONLY);
	if (fd == -1)
		return (0);
	close(fd);
	return (1);
}

void	copy_map(char **map, char *path)
{
	int	fd;
	int	i;
	int	len;

	i = 0;
	fd = open(path, O_RDONLY);
	if (fd == -1)
		error("Error: Cant open in copy_map.\n");
	map[i] = get_next_line(fd);
	if (!map[i])
		return ((void)close(fd));
	len = ft_strlen(map[i]);
	if (map[i] && len < 4)
		return (free(map[i]), map[i] = NULL, (void)close(fd));
	while (map[i] != NULL)
	{
		if (map[i][ft_strlen(map[i]) - 1] == '\n')
			map[i][ft_strlen(map[i]) - 1] = '\0';
		++i;
		map[i] = get_next_line(fd);
	}
	close(fd);
}

bool	is_valid_chars(char **map)
{
	int	i;
	int	j;

	i = 0;
	while (map[i])
	{
		j = 0;
		while (map[i][j])
		{
			if (map[i][j] != '1' && map[i][j] != '0' && map[i][j] != 'C'
				&& map[i][j] != 'P' && map[i][j] != 'E')
				return (0);
			++j;
		}
		++i;
	}
	return (1);
}
