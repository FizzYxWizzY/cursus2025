/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   rendering_update_game.c                            :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: miflury <miflury@student.42lausanne.ch>    +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2026/05/06 20:11:48 by miflury           #+#    #+#             */
/*   Updated: 2026/05/06 23:54:02 by miflury          ###   ########.fr       */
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




t_img	*get_player_anim(t_game *game)
{
	t_img	*anim;

	if (game->player.is_moving && game->player.rev)
		anim = &game->revrun[game->frame % 6];
	else if (game->player.is_moving && !game->player.rev)
		anim = &game->run[game->frame % 6];
	else if (!game->player.is_moving && game->player.rev)
		anim = &game->revidle[game->frame % 9];
	else if (!game->player.is_moving && !game->player.rev)
		anim = &game->idle[game->frame % 9];
	return (anim);
}

int	update_game(t_game *game)
{
	static long	last_frame_anim[2];
	struct timeval	now;
	long			now_ms;
	t_img			*anim;
	t_img			frame;

	gettimeofday(&now, NULL);
	now_ms = (now.tv_sec * 1000) + (now.tv_usec / 1000);
	if (!should_update_frame(&last_frame_anim[0], now_ms))
		return (0);
	update_animation(game, &last_frame_anim[1], now_ms);
	move_player(game);
	update_camera(game);
	check_interactions(game);
	anim = get_player_anim(game);
	frame = make_frame(game, anim);
	mlx_put_image_to_window(game->mlx.mlx, game->mlx.mlx_win,
		frame.image, 0, 0);
	mlx_destroy_image(game->mlx.mlx, frame.image);
	return (0);
}
