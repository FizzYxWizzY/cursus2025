/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   rendering_update_game.c                            :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: miflury <miflury@student.42lausanne.ch>    +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2026/05/06 20:11:48 by miflury           #+#    #+#             */
/*   Updated: 2026/05/06 21:21:33 by miflury          ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "../../includes/so_long.h"






int update_game(t_game *game)
{
	static long last_frame = 0;
	static long last_anim = 0;
	struct timeval now;
	long now_ms;

	gettimeofday(&now, NULL);
	now_ms = (now.tv_sec * 1000) + (now.tv_usec / 1000);

	// env 30fps
	if (now_ms - last_frame < 33)
		return (0);
	last_frame = now_ms;

	// anim change toute les 250 ms
	if (now_ms - last_anim >= 250)
	{
		last_anim = now_ms;
		game->frame++;
		if (game->player.is_moving)
			printf("steps: %d.\n", ++game->player.steps);
	}

	// player move
	if (game->player.up && game->map[((game->player.y + 16) / 64)][(game->player.x + 32) / 64] != '1')
		game->player.y -= 5;
	if (game->player.down && game->map[((game->player.y + 64) / 64)][(game->player.x + 32) / 64] != '1')
		game->player.y += 5;
	if (game->player.left && game->map[((game->player.y + 48) / 64)][((game->player.x) / 64)] != '1')
		game->player.x -= 5;
	if (game->player.right && game->map[((game->player.y + 48) / 64)][(game->player.x + 64) / 64] != '1')
		game->player.x += 5;
	
	// cam move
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

	if (game->map[((game->player.y + 32) / 64)][(game->player.x + 32) / 64] == 'C')
	{
		game->map[((game->player.y + 32) / 64)][(game->player.x + 32) / 64] = '0';
		game->coins_collected++;
	}
	else if (game->map[((game->player.y + 32) / 64)][(game->player.x + 32) / 64] == 'E'
		&& game->coins_collected == game->coins_total)
	{
		write(1, "You Won!\n", 9);
		clean_exit(game);
	}

	t_img *anim;
	if (game->player.is_moving && game->player.rev)
		anim = &game->revrun[game->frame % 6];
	else if (game->player.is_moving && !game->player.rev)
		anim = &game->run[game->frame % 6];
	else if (!game->player.is_moving && game->player.rev)
		anim = &game->revidle[game->frame % 9];
	else if (!game->player.is_moving && !game->player.rev)
		anim = &game->idle[game->frame % 9];

	t_img frame = make_frame(game, anim);
	mlx_put_image_to_window(game->mlx.mlx, game->mlx.mlx_win,
	frame.image, 0, 0);

	mlx_destroy_image(game->mlx.mlx, frame.image);
	return (0);
}
