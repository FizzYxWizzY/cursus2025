/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   main.c                                             :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: miflury <miflury@student.42lausanne.ch>    +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2025/10/13 23:06:18 by miflury           #+#    #+#             */
/*   Updated: 2026/04/16 09:53:30 by miflury          ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "../includes/so_long.h"

// img finn: 32x32 (x28frames) 896x32 idle: 0-8, run: 9-14
// update : Upscaled to 64x64.

int	main(int argc, char **argv)
{
	t_game	game;

	if (argc != 2)
		error("Usage: ./so_long <./maps/file.ber>.\n");
	game.map = parsing(argv[1]);
	if (game.map == NULL)
		return (1);
	rendering(&game);	
	free_tab(game.map);
	return (0);
}
