/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   main.c                                             :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: miflury <miflury@student.42lausanne.ch>    +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2025/10/13 23:06:18 by miflury           #+#    #+#             */
/*   Updated: 2025/10/30 11:42:01 by miflury          ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "../includes/so_long.h"

// img finn: 32x32 (x28frames) 896x32 idle: 0-8, run: 9-14
// update : Upscaled to 64x64.

int	main(int argc, char **argv)
{
	t_game	game;
	int		i;
	
	if (argc != 2)
	{
		write(2, "Usage: ./so_long <./maps/file.ber>.\n", 36);
		return (1);
	}
	game.map = parsing(argv[1]);
	if (game.map == NULL)
		return (1);
	i = 0;
	while (game.map[i])
	{
		printf("map: \'%s\'\n", game.map[i]);
		++i;
	}
	// anime loop
	rendering(&game);	
	
	free_tab(game.map);
	return (0);
}
