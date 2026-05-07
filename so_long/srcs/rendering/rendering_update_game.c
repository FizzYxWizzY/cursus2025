/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   rendering_update_game.c                            :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: miflury <miflury@student.42lausanne.ch>    +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2026/05/06 20:11:48 by miflury           #+#    #+#             */
/*   Updated: 2026/05/07 18:31:59 by miflury          ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "../../includes/so_long.h"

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
	static long		last_frame_anim[2];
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
