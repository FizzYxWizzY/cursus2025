/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   rendering_update_game_utils.c                      :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: miflury <miflury@student.42lausanne.ch>    +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2026/05/07 18:30:52 by miflury           #+#    #+#             */
/*   Updated: 2026/05/07 18:31:43 by miflury          ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "../../includes/so_long.h"

int	should_update_frame(long *last_frame, long now_ms)
{
	if (now_ms - *last_frame < 33)
		return (0);
	*last_frame = now_ms;
	return (1);
}

void	update_animation(t_game *game, long *last_anim, long now_ms)
{
	if (now_ms - *last_anim >= 250)
	{
		*last_anim = now_ms;
		game->frame++;
		if (game->player.is_moving)
			printf("steps: %d.\n", ++game->player.steps);
	}
}

void	move_player(t_game *game)
{
	if (game->player.up && game->map[((game->player.y + 16) / 64)]
		[(game->player.x + 32) / 64] != '1')
		game->player.y -= 5;
	if (game->player.down && game->map[((game->player.y + 64) / 64)]
		[(game->player.x + 32) / 64] != '1')
		game->player.y += 5;
	if (game->player.left && game->map[((game->player.y + 48) / 64)]
		[((game->player.x) / 64)] != '1')
		game->player.x -= 5;
	if (game->player.right && game->map[((game->player.y + 48) / 64)]
		[(game->player.x + 64) / 64] != '1')
		game->player.x += 5;
}

void	update_camera(t_game *game)
{
	game->cam.x = game->player.x + 32 - game->cam.width / 2;
	game->cam.y = game->player.y + 32 - game->cam.height / 2;
	if (game->cam.x < 0)
		game->cam.x = 0;
	if (game->cam.y < 0)
		game->cam.y = 0;
	if (game->cam.x > game->background.img_width - game->cam.width)
		game->cam.x = game->background.img_width - game->cam.width;
	if (game->cam.y > game->background.img_height - game->cam.height)
		game->cam.y = game->background.img_height - game->cam.height;
}

void	check_interactions(t_game *g)
{
	if (g->map[((g->player.y + 32) / 64)][(g->player.x + 32) / 64] == 'C')
	{
		g->map[((g->player.y + 32) / 64)][(g->player.x + 32) / 64] = '0';
		g->coins_collected++;
	}
	else if (g->map[((g->player.y + 32) / 64)][(g->player.x + 32) / 64] == 'E'
		&& g->coins_collected == g->coins_total)
	{
		write(1, "You Won!\n", 9);
		clean_exit(g);
	}
}
