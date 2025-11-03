/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   rendering.c                                        :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: miflury <miflury@student.42lausanne.ch>    +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2025/10/28 15:23:51 by miflury           #+#    #+#             */
/*   Updated: 2025/11/03 23:46:08 by miflury          ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "../../includes/so_long.h"

// img finn: 32x32 (x28frames) 896x32 idle: 0-8, run: 9-14
// update : Upscaled to 64x64.

// please dont break fdp d render, si tu clignote noir j te crame T_T
void	rendering(t_game *game)
{
	init_player(&game->player, game->map);
	init_mlx(&game->mlx, game->map, &game->cam);
	load_animations(&game->mlx, game->idle,
		game->revidle, game->run, game->revrun);
	build_stage(game);
	game->frame = 0;
	// game loop a ~30fps (a retest en 60fps en cluster)
	mlx_hook(game->mlx.mlx_win, ON_KEYDOWN, 1L << 0, key_down, game);
	mlx_hook(game->mlx.mlx_win, ON_KEYUP, 1L << 1, key_up, &game->player);
	mlx_loop_hook(game->mlx.mlx, update_game, game);
	mlx_loop(game->mlx.mlx);
}
