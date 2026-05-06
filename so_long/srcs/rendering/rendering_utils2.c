/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   rendering_utils2.c                                 :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: miflury <miflury@student.42lausanne.ch>    +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2025/10/30 10:59:08 by miflury           #+#    #+#             */
/*   Updated: 2026/05/06 21:29:51 by miflury          ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "../../includes/so_long.h"

// TODO: make_frame: change frame to screen size instead of map size.
// less to draw -> quicker frame build

void	init_player(t_move  *player, char **map)
{
	int xy[2];

	find_start(map, (int *)xy);
	player->x = xy[0] * 64;
	player->y = xy[1] * 64;
	player->up = 0;
	player->down = 0;
	player->left = 0;
	player->right = 0;
	player->rev = 0;
	player->is_moving = 0;
	player->steps = 0;
}
