/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   rendering.c                                        :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: miflury <miflury@student.42lausanne.ch>    +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2025/10/28 15:23:51 by miflury           #+#    #+#             */
/*   Updated: 2026/04/15 18:27:56 by miflury          ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "../../includes/so_long.h"

// img finn: 32x32 (x28frames) 896x32 idle: 0-8, run: 9-14
// update : Upscaled to 64x64.

// please dont break fdp d render, si tu clignote noir j te crame T_T
static void	free_image(t_game *game, t_img *img)
{
	if (img && img->image)
		mlx_destroy_image(game->mlx.mlx, img->image);
}

static void	free_game_images(t_game *game)
{
	int	i;

	i = -1;
	while (++i < 9)
	{
		free_image(game, &game->idle[i]);
		free_image(game, &game->revidle[i]);
		if (i < 6)
		{
			free_image(game, &game->run[i]);
			free_image(game, &game->revrun[i]);
			free_image(game, &game->coin[i]);
			free_image(game, &game->portal[i]);
		}
	}
	free_image(game, &game->background);
}

static void	free_game_mlx(t_game *game)
{
	if (game->mlx.mlx_win)
		mlx_destroy_window(game->mlx.mlx, game->mlx.mlx_win);
	if (game->mlx.mlx)
	{
		mlx_destroy_display(game->mlx.mlx);
		free(game->mlx.mlx);
	}
}

int	clean_exit(t_game *game)
{
	free_game_images(game);
	if (game->map)
		free_tab(game->map);
	free_game_mlx(game);
	exit(0);
}

void	rendering(t_game *game)
{
	init_player(&game->player, game->map);
	init_mlx(&game->mlx, game->map, &game->cam);
	load_animations(game);
	build_stage(game);
	game->frame = 0;
	mlx_hook(game->mlx.mlx_win, ON_DESTROY, 0, clean_exit, game);
	mlx_hook(game->mlx.mlx_win, ON_KEYDOWN, 1L << 0, key_down, game);
	mlx_hook(game->mlx.mlx_win, ON_KEYUP, 1L << 1, key_up, &game->player);
	mlx_loop_hook(game->mlx.mlx, update_game, game);
	mlx_loop(game->mlx.mlx);
}
