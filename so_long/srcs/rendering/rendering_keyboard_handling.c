/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   rendering_keyboard_handling.c                      :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: miflury <miflury@student.42lausanne.ch>    +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2025/10/30 11:02:24 by miflury           #+#    #+#             */
/*   Updated: 2025/10/30 11:04:39 by miflury          ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "../../includes/so_long.h"

int	key_down(int keycode, t_move *player)
{
	if (keycode == KEY_ESC)
		exit (0);
	if (keycode == KEY_UP || keycode == KEY_W)
	{
		player->down = 0;
		player->up = 1;
	}
	else if (keycode == KEY_LEFT || keycode == KEY_A)
	{
		player->right = 0;
		player->left = 1;
		player->rev = 1;
	}
	else if (keycode == KEY_DOWN || keycode == KEY_S)
	{
		player->up = 0;
		player->down = 1;
	}
	else if (keycode == KEY_RIGHT || keycode == KEY_D)
	{
		player->left = 0;
		player->right = 1;
		player->rev = 0;
	}
	if (player->left || player->right || player->up || player->down)
		player->is_moving = 1;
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
