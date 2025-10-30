/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   rendering.c                                        :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: miflury <miflury@student.42lausanne.ch>    +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2025/10/28 15:23:51 by miflury           #+#    #+#             */
/*   Updated: 2025/10/30 04:15:17 by miflury          ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "../../includes/so_long.h"

// img finn: 32x32 (x28frames) 896x32 idle: 0-8, run: 9-14
// update : Upscaled to 64x64.

void	init_mlx(t_mlx *mlx, char **map)
{
	int	x;
	int	y;

	y = 0;
	x = ft_strlen(map[0]);
	while (map[y])
		++y;
	mlx->mlx = mlx_init();
	mlx->mlx_win = mlx_new_window(mlx->mlx, (x * 64), (y * 64), "So_Long");
}

int get_pixel_color(t_img *img, int x, int y)
{
    char	*p;

	p = img->pixels + (y * img->line_length + x * (img->bits_per_pixel / 8));
    return (*(int *)p);
}

t_img	get_frame(void *mlx, t_img *sheet, int fwidth, int fheight, int findex)
{
	int		x;
	int		y;
	int		src_x;
	int		src_pixel;
	int		dst_pixel;
	t_img	frame;

	y = 0;
	frame.image = mlx_new_image(mlx, fwidth, fheight);
	frame.pixels = mlx_get_data_addr(frame.image,
		&frame.bits_per_pixel, &frame.line_length, &frame.endian);
	src_x = findex * fwidth;
	while (y < fheight)
	{
		x = 0;
		while (x < fwidth)
		{
			src_pixel = (y * sheet->line_length) + (src_x + x) * (sheet->bits_per_pixel / 8);
			dst_pixel = (y * frame.line_length) + x * (frame.bits_per_pixel / 8);
			*(int *)(frame.pixels + dst_pixel) = *(int *)(sheet->pixels + src_pixel);
			++x;
		}
		++y;
	}
	return (frame);
}

t_img	get_revframe(void *mlx, t_img *sheet, int fwidth, int fheight, int findex)
{
	int		x;
	int		y;
	int		src_x;
	int		src_pixel;
	int		dst_pixel;
	t_img	frame;

	y = 0;
	frame.image = mlx_new_image(mlx, fwidth, fheight);
	frame.pixels = mlx_get_data_addr(frame.image,
		&frame.bits_per_pixel, &frame.line_length, &frame.endian);
	src_x = findex * fwidth;
	while (y < fheight)
	{
		x = 0;
		while (x < fwidth)
		{
			src_pixel = (y * sheet->line_length) + (src_x + x) * (sheet->bits_per_pixel / 8);
			dst_pixel = (y * frame.line_length) + ((fwidth - 1) - x) * (frame.bits_per_pixel / 8);
			*(int *)(frame.pixels + dst_pixel) = *(int *)(sheet->pixels + src_pixel);
			++x;
		}
		++y;
	}
	return (frame);
}

void	load_animations(t_mlx *mlx, t_img *idle, t_img *revidle, t_img *run, t_img *revrun)
{
	int		i;
	t_img	sprite;
	
	i = 0;
	sprite.image = mlx_xpm_file_to_image(mlx->mlx, "./img/FinnSprite64.xpm",
		&sprite.img_width, &sprite.img_height);
	if (!sprite.image)
	{
    	write(2, "Error: failed to load XPM\n", 26);
    	return ;
	}
	sprite.pixels = mlx_get_data_addr(sprite.image, &sprite.bits_per_pixel,
		&sprite.line_length, &sprite.endian);
	while (i < 9)
	{
		idle[i] = get_frame(mlx->mlx, &sprite, 64, 64, i);
		revidle[i] = get_revframe(mlx->mlx, &sprite, 64, 64, i);
		++i;
	}
	while (i < 15)
	{
		run[i - 9] = get_frame(mlx->mlx, &sprite, 64, 64, i);
		revrun[i - 9] = get_revframe(mlx->mlx, &sprite, 64, 64, i);
		++i;
	}
	mlx_destroy_image(mlx->mlx, sprite.image);
}

t_img	make_frame(t_mlx *mlx, t_img *perso, int px, int py, t_img *bg)
{
	int		x;
	int		y;
	int		src_pixel;
	int		dst_pixel;
	t_img	frame;
	// copy bg to frame
	y = 0;
	frame.image = mlx_new_image(mlx->mlx, bg->img_width, bg->img_height);
	frame.pixels = mlx_get_data_addr(frame.image,
		&frame.bits_per_pixel, &frame.line_length, &frame.endian);
	while (y < bg->img_height)
	{
		x = 0;
		while (x < bg->img_width)
		{
			src_pixel = (y * bg->line_length) +  (x * (bg->bits_per_pixel / 8));
			dst_pixel = (y * frame.line_length) + (x * (frame.bits_per_pixel / 8));
			*(int *)(frame.pixels + dst_pixel) = *(int *)(bg->pixels + src_pixel);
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
				dst_pixel = ((y + py) * frame.line_length)
					+ (x + px) * (frame.bits_per_pixel / 8);
				*(int *)(frame.pixels + dst_pixel)
					= *(int *)(perso->pixels + src_pixel);
			}
			++x;
		}
		++y;
	}
	return (frame);
}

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
}

void	build_stage(t_game *game)
{
	int		x;
	int		y;
	int		src_pixel;
	int		dst_pixel;
	t_img	ground;
	t_img	wall;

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
		game->frame = (game->frame + 1) % 6;
	}

	// Déplacement du joueur
	if (game->player.up && game->map[((game->player.pos_y + 16) / 64)][(game->player.pos_x + 32) / 64] != '1')
		game->player.pos_y -= 5;
	if (game->player.down && game->map[((game->player.pos_y + 64) / 64)][(game->player.pos_x + 32) / 64] != '1')
		game->player.pos_y += 5;
	if (game->player.left && game->map[((game->player.pos_y + 48) / 64)][((game->player.pos_x) / 64)] != '1')
		game->player.pos_x -= 5;
	if (game->player.right && game->map[((game->player.pos_y + 48) / 64)][(game->player.pos_x + 64) / 64] != '1')
		game->player.pos_x += 5;


	t_img *anim;
	if (game->player.is_moving && game->player.rev)
		anim = &game->revrun[game->frame];
	else if (game->player.is_moving && !game->player.rev)
		anim = &game->run[game->frame];
	else if (!game->player.is_moving && game->player.rev)
		anim = &game->revidle[game->frame];
	else if (!game->player.is_moving && !game->player.rev)
		anim = &game->idle[game->frame];



	t_img frame = make_frame(&game->mlx, anim, game->player.pos_x, game->player.pos_y, &game->background);
	mlx_clear_window(game->mlx.mlx, game->mlx.mlx_win);
	mlx_put_image_to_window(game->mlx.mlx, game->mlx.mlx_win, frame.image, 0, 0);
	mlx_destroy_image(game->mlx.mlx, frame.image);
	return (0);
}

// please dont break fdp d render, si tu clignote noir j te crame T_T
void	rendering(t_game *game)
{
	init_player(&game->player, game->map);
	init_mlx(&game->mlx, game->map);
	load_animations(&game->mlx, game->idle, game->revidle, game->run, game->revrun);
	build_stage(game);
	game->frame = 0;
	// game loop a ~30fps (a retest en 60fps en cluster)
	mlx_hook(game->mlx.mlx_win, 2, 1L << 0, key_down, &game->player);
	mlx_hook(game->mlx.mlx_win, 3, 1L << 1, key_up, &game->player);
	mlx_loop_hook(game->mlx.mlx, update_game, game);
	mlx_loop(game->mlx.mlx);
}



// int	render_loop(t_mlx *mlx)
// {
// 	static int frame = 0;
// 	t_img screen;
// 	t_img *animation = mlx->current_anim;
// 	t_move *player = mlx->player;

// 	screen = make_frame(mlx, &animation[frame],
// 		300 + (100 * player->left) - (100 * player->right),
// 		300, &mlx->background);

// 	mlx_clear_window(mlx->mlx, mlx->mlx_win);
// 	mlx_put_image_to_window(mlx->mlx, mlx->mlx_win, screen.image, 0, 0);
// 	frame = (frame + 1) % 9;

// 	usleep(250000);
// 	mlx_destroy_image(mlx->mlx, screen.image);
// 	return (0);
// }

// void	test_animation(t_mlx *mlx, t_img *idle, t_img *revidle, t_img *run, t_img *revrun, t_img *background)
// {
// 	int	i;
// 	int	y;

// 	i = 0;
// 	y = 0;
// 	while (1)
// 	{
// 		mlx_clear_window(mlx->mlx, mlx->mlx_win);
		
// 		mlx_put_image_to_window(mlx->mlx, mlx->mlx_win, background->image, 0, 0);

// 		mlx_put_image_to_window(mlx->mlx, mlx->mlx_win, revidle[y].image,
// 			((SCREENWIDTH - 128) / 2), ((SCREENHEIGHT - 64) / 2));
// 		mlx_put_image_to_window(mlx->mlx, mlx->mlx_win, idle[y].image,
// 			((SCREENWIDTH + 32) / 2), ((SCREENHEIGHT - 64) / 2));
// 		mlx_put_image_to_window(mlx->mlx, mlx->mlx_win, revrun[i].image,
// 			((SCREENWIDTH - 256) / 2), ((SCREENHEIGHT - 64) / 2));
// 		mlx_put_image_to_window(mlx->mlx, mlx->mlx_win, run[i].image,
// 			((SCREENWIDTH + 160) / 2), ((SCREENHEIGHT - 64) / 2));
// 		i = (i + 1) % 6;
// 		y = (y + 1) % 9;
// 		usleep(250000);
// 	}
// }

/*
void	rendering(t_game *game)
{
	int xy[2];

	init_player(&game->player, game->map);
	find_start(game->map, (int *)xy);
	game->player.pos_x = xy[0] * 64;
	game->player.pos_y = xy[1] * 64;
	init_mlx(&game->mlx, game->map);
	load_animations(&game->mlx, game->idle, game->revidle, game->run, game->revrun);
	// load_background(&game->mlx, &game->background);
	// mlx_destroy_image(game->mlx.mlx, game->background.image);
	build_stage(game);


	test_animation2(&game->mlx, game->run, &game->background, &game->player);
	
	// mlx_hook(mlx.mlx_win, ON_KEYDOWN, 1L << 0, key_down, &player);
	// mlx_loop_hook(mlx.mlx, rendering, &player);


	
}
*/

// void	test_animation2(t_mlx *mlx, t_img *animation, t_img *background, t_move *player)
// {
// 	int				y;
// 	t_img			screen;
// 	struct timeval	t;
// 	struct timeval	ta;
// 	long int		ms;
// 	long int		ams;
	
// 	screen.image = NULL;
// 	// i = 0;
// 	y = 0;
// 	// instead of test_animation,
// 	// trying to animate via copying everything in 1 image
// 	// instead of puting everything to sceen with differants images
// 	gettimeofday(&t, NULL);
// 	gettimeofday(&ta, NULL);
// 	ms = ((t.tv_sec * 1000) + (t.tv_usec / 1000));
// 	ams = ms;
// 	while (1)
// 	{
// 		gettimeofday(&t, NULL);
// 		if ((t.tv_sec * 1000) + (t.tv_usec / 1000) - ms >= 33)
// 		{
// 			if (screen.image)
// 				mlx_destroy_image(mlx->mlx, screen.image);
// 			screen = make_frame(mlx, &animation[y],
// 				player->pos_x, player->pos_y, background);
			
// 			mlx_clear_window(mlx->mlx, mlx->mlx_win);
// 			mlx_put_image_to_window(mlx->mlx, mlx->mlx_win, screen.image, 0, 0);
// 			// i = (i + 1) % 6;
			
// 			ms = ((t.tv_sec * 1000) + (t.tv_usec / 1000));
// 			gettimeofday(&ta, NULL);
// 			if ((ta.tv_sec * 1000) + (ta.tv_usec / 1000) - ams >= 250)
// 			{
// 				ams = ((ta.tv_sec * 1000) + (ta.tv_usec / 1000));
// 				y = (y + 1) % 6;
// 			}
// 			// player->pos_x += 5;
// 			// player->pos_y += 3;
// 		}
// 	}
// }

// void	load_background(t_mlx *mlx, t_img *background)
// {
// 	background->image = mlx_xpm_file_to_image(mlx->mlx, "./img/grass.xpm",
// 		&background->img_width, &background->img_height);
// 	if (!background->image)
// 	{
//     	write(2, "Error: failed to load XPM\n", 26);
//     	return ;
// 	}
// 	background->pixels = mlx_get_data_addr(background->image, &background->bits_per_pixel,
// 		&background->line_length, &background->endian);
// }