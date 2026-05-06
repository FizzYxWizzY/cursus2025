/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   rendering_utils2.c                                 :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: miflury <miflury@student.42lausanne.ch>    +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2025/10/30 10:59:08 by miflury           #+#    #+#             */
/*   Updated: 2026/04/15 18:03:19 by miflury          ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "../../includes/so_long.h"

// TODO: make_frame: change frame to screen size instead of map size.
// less to draw -> quicker frame build

t_img	make_frame(t_game *game,t_img *perso)
{
	int		x;
	int		y;
	int		src_pixel;
	int		dst_pixel;
	t_img	frame;
	struct timeval now;
	int		coin_frame_idx;
	int		float_offset_y;
	long	time_ms;

	gettimeofday(&now, NULL);
	time_ms = (now.tv_sec * 1000) + (now.tv_usec / 1000);
	coin_frame_idx = (time_ms / 150) % 6;
	float_offset_y = (int)(sin(time_ms / 300.0) * 6.0);
	// copy bg to frame
	y = 0;
	frame.image = mlx_new_image(game->mlx.mlx, game->cam.width, game->cam.height);
	frame.pixels = mlx_get_data_addr(frame.image,
		&frame.bits_per_pixel, &frame.line_length, &frame.endian);
	while (y < game->cam.height)
	{
		x = 0;
		while (x < game->cam.width)
		{
			src_pixel = ((y + game->cam.offset_y) * game->background.line_length) +  ((x + game->cam.offset_x) * (game->background.bits_per_pixel / 8));
			dst_pixel = (y * frame.line_length) + (x * (frame.bits_per_pixel / 8));
			*(int *)(frame.pixels + dst_pixel) = *(int *)(game->background.pixels + src_pixel);
			
			if (game->map[(y + game->cam.offset_y) / 64][(x + game->cam.offset_x) / 64] == 'C')
			{
				int cx = (x + game->cam.offset_x) % 64;
				int cy = (y + game->cam.offset_y) % 64;
				t_img *c_frame = &game->coin[coin_frame_idx];
				int start_x = (64 - c_frame->img_width) / 2;
				int start_y = ((64 - c_frame->img_height) / 2) + float_offset_y;
				if (cx >= start_x && cx < start_x + c_frame->img_width && cy >= start_y && cy < start_y + c_frame->img_height)
				{
					int img_x = cx - start_x;
					int img_y = cy - start_y;
					int cp = (img_y * c_frame->line_length) + img_x * (c_frame->bits_per_pixel / 8);
					if (get_pixel_color(c_frame, img_x, img_y) != 0xFF00FF)
						*(int *)(frame.pixels + dst_pixel) = *(int *)(c_frame->pixels + cp);
				}
			}
			else if (game->map[(y + game->cam.offset_y) / 64][(x + game->cam.offset_x) / 64] == 'E')
			{
				int cx = (x + game->cam.offset_x) % 64;
				int cy = (y + game->cam.offset_y) % 64;
				int p_idx = (game->coins_collected == game->coins_total) ? coin_frame_idx : 0;
				t_img *p_frame = &game->portal[p_idx];
				int cp = (cy * p_frame->line_length) + cx * (p_frame->bits_per_pixel / 8);
				if (get_pixel_color(p_frame, cx, cy) != 0xFF00FF)
					*(int *)(frame.pixels + dst_pixel) = *(int *)(p_frame->pixels + cp);
			}
			++x;
		}
		++y;
	}
	// copy perso
	y = 0;
	while (y < 64)
	{
		x = 0;
		while (x < 64)
		{
			if (get_pixel_color(perso, x, y) != 0xFF00FF)
			{
				src_pixel = (y * perso->line_length)
					+ x * (perso->bits_per_pixel / 8);
				dst_pixel = ((y + game->player.pos_y - game->cam.offset_y) * frame.line_length)
					+ (x + game->player.pos_x - game->cam.offset_x) * (frame.bits_per_pixel / 8);
				*(int *)(frame.pixels + dst_pixel)
					= *(int *)(perso->pixels + src_pixel);
			}
			++x;
		}
		++y;
	}
	return (frame);
}

void	build_stage(t_game *game)
{
	int		x;
	int		y;
	int		src_pixel;
	int		dst_pixel;
	t_img	ground;
	t_img	wall;

	game->coins_total = 0;
	game->coins_collected = 0;
	ground.image = mlx_xpm_file_to_image(game->mlx.mlx, "./img/Wooden_Floor_64x64.xpm",
		&ground.img_width, &ground.img_height);
	if (!ground.image)
	{
		write(2, "Error: failed to load XPM\n", 26);
    	return ;
	}
	ground.pixels = mlx_get_data_addr(ground.image, &ground.bits_per_pixel, &ground.line_length, &ground.endian);

	wall.image = mlx_xpm_file_to_image(game->mlx.mlx, "./img/Water_64x64.xpm",
		&wall.img_width, &wall.img_height);
	if (!wall.image)
	{
		write(2, "Error: failed to load XPM\n", 26);
		mlx_destroy_image(game->mlx.mlx, ground.image);
    	return ;
	}
	wall.pixels = mlx_get_data_addr(wall.image, &wall.bits_per_pixel, &wall.line_length, &wall.endian);

	x = ft_strlen(game->map[0]);
	y = 0;
	while (game->map[y])
		++y;
	game->background.img_height = y * 64;
	game->background.img_width = x * 64;
	game->background.image = mlx_new_image(game->mlx.mlx, x * 64, y * 64);
	if (!game->background.image)
	{
		write(2, "Error: failed to load XPM\n", 26);
    	return ;
	}
	game->background.pixels = mlx_get_data_addr(game->background.image, &game->background.bits_per_pixel,
		&game->background.line_length, &game->background.endian);
	y = 0;
	while (y < game->background.img_height)
	{
		x = 0;
		while (x < game->background.img_width)
		{
			if (game->map[y / 64][x / 64] == '0' || game->map[y / 64][x / 64] == 'P' || game->map[y / 64][x / 64] == 'C' || game->map[y / 64][x / 64] == 'E')
			{
				src_pixel = ((y % 64) * ground.line_length) +  ((x % 64) * (ground.bits_per_pixel / 8));
				dst_pixel = (y * game->background.line_length) + (x * (game->background.bits_per_pixel / 8));
				*(int *)(game->background.pixels + dst_pixel) = *(int *)(ground.pixels + src_pixel);
				if (game->map[y / 64][x / 64] == 'C' && x % 64 == 0 && y % 64 == 0)
					game->coins_total++;
			}
			else if (game->map[y / 64][x / 64] == '1')
			{
				src_pixel = ((y % 64) * wall.line_length) +  ((x % 64) * (wall.bits_per_pixel / 8));
				dst_pixel = (y * game->background.line_length) + (x * (game->background.bits_per_pixel / 8));
				*(int *)(game->background.pixels + dst_pixel) = *(int *)(wall.pixels + src_pixel);
			}
			++x;
		}
		++y;
	}
	mlx_destroy_image(game->mlx.mlx, ground.image);
	mlx_destroy_image(game->mlx.mlx, wall.image);
}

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
	if (game->player.up && game->map[((game->player.pos_y + 16) / 64)][(game->player.pos_x + 32) / 64] != '1')
		game->player.pos_y -= 5;
	if (game->player.down && game->map[((game->player.pos_y + 64) / 64)][(game->player.pos_x + 32) / 64] != '1')
		game->player.pos_y += 5;
	if (game->player.left && game->map[((game->player.pos_y + 48) / 64)][((game->player.pos_x) / 64)] != '1')
		game->player.pos_x -= 5;
	if (game->player.right && game->map[((game->player.pos_y + 48) / 64)][(game->player.pos_x + 64) / 64] != '1')
		game->player.pos_x += 5;
	
	// cam move
	game->cam.offset_x = game->player.pos_x + 32 - game->cam.width / 2;
	game->cam.offset_y = game->player.pos_y + 32 - game->cam.height / 2;
	if (game->cam.offset_x < 0)
		game->cam.offset_x = 0;
	if (game->cam.offset_y < 0)
		game->cam.offset_y = 0;
	if (game->cam.offset_x > game->background.img_width - game->cam.width)
		game->cam.offset_x = game->background.img_width - game->cam.width;
	if (game->cam.offset_y > game->background.img_height - game->cam.height)
		game->cam.offset_y = game->background.img_height - game->cam.height;

	if (game->map[((game->player.pos_y + 32) / 64)][(game->player.pos_x + 32) / 64] == 'C')
	{
		game->map[((game->player.pos_y + 32) / 64)][(game->player.pos_x + 32) / 64] = '0';
		game->coins_collected++;
		// printf("Coins collected: %d / %d\n", game->coins_collected, game->coins_total);
	}
	else if (game->map[((game->player.pos_y + 32) / 64)][(game->player.pos_x + 32) / 64] == 'E' && game->coins_collected == game->coins_total)
	{
		printf("You won!\n");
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
	// mlx_clear_window(game->mlx.mlx, game->mlx.mlx_win);
	// mlx_put_image_to_window(game->mlx.mlx, game->mlx.mlx_win, frame.image, 0, 0);
	mlx_put_image_to_window(game->mlx.mlx, game->mlx.mlx_win,
	frame.image, 0, 0);

	mlx_destroy_image(game->mlx.mlx, frame.image);
	return (0);
}

void	init_player(t_move  *player, char **map)
{
	int xy[2];

	find_start(map, (int *)xy);
	player->pos_x = xy[0] * 64;
	player->pos_y = xy[1] * 64;
	player->up = 0;
	player->down = 0;
	player->left = 0;
	player->right = 0;
	player->rev = 0;
	player->is_moving = 0;
	player->steps = 0;
}
