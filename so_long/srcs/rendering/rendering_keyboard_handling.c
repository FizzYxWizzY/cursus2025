/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   rendering_keyboard_handling.c                      :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: miflury <miflury@student.42lausanne.ch>    +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2025/10/30 11:02:24 by miflury           #+#    #+#             */
/*   Updated: 2026/05/05 23:59:18 by miflury          ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "../../includes/so_long.h"

void up(t_game *game)
{
	game->player.down = 0;
	game->player.up = 1;
}

void down(t_game *game)
{
	game->player.up = 0;
	game->player.down = 1;
}

int	key_down(int keycode, t_game *game)
{
	if (keycode == KEY_ESC)
		clean_exit(game);
	if (keycode == KEY_UP || keycode == KEY_W)
		up(game);
	else if (keycode == KEY_LEFT || keycode == KEY_A)
	{
		game->player.right = 0;
		game->player.left = 1;
		game->player.rev = 1;
	}
	else if (keycode == KEY_DOWN || keycode == KEY_S)
		down(game);
	else if (keycode == KEY_RIGHT || keycode == KEY_D)
	{
		game->player.left = 0;
		game->player.right = 1;
		game->player.rev = 0;
	}
	if (game->player.left || game->player.right
		|| game->player.up || game->player.down)
		game->player.is_moving = 1;
	return (0);
}

int	key_up(int keycode, t_move *player)
{
	if (keycode == KEY_UP || keycode == KEY_W)
		player->up = 0;
	else if (keycode == KEY_LEFT || keycode == KEY_A)
		player->left = 0;
	else if (keycode == KEY_DOWN || keycode == KEY_S)
		player->down = 0;
	else if (keycode == KEY_RIGHT || keycode == KEY_D)
		player->right = 0;
	if (!player->left && !player->right && !player->up && !player->down)
		player->is_moving = 0;
	return (0);
}
