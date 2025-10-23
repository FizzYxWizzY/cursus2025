/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   main.c                                             :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: miflury <miflury@student.42lausanne.ch>    +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2025/10/13 23:06:18 by miflury           #+#    #+#             */
/*   Updated: 2025/10/23 15:08:58 by miflury          ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "../includes/so_long.h"

// img finn: 32x32 (x28frames) 896x32 idle: 0-8, run: 9-14
// update : Upscaled to 64x64.

void	init_mlx(t_mlx *mlx)
{
	mlx->mlx = mlx_init();
	mlx->mlx_win = mlx_new_window(mlx->mlx, SCREENWIDTH, SCREENHEIGHT, "So_Long");
}

int get_pixel_color(t_img *img, int x, int y)
{
    char	*pixel;

	pixel = img->pixels + (y * img->line_length + x * (img->bits_per_pixel / 8));
    return (*(int *)pixel);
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
}

void	test_animation(t_mlx *mlx, t_img *idle, t_img *revidle, t_img *run, t_img *revrun, t_img *background)
{
	int	i;
	int	y;

	i = 0;
	y = 0;
	while (1)
	{
		mlx_clear_window(mlx->mlx, mlx->mlx_win);
		
		mlx_put_image_to_window(mlx->mlx, mlx->mlx_win, background->image, 0, 0);

		mlx_put_image_to_window(mlx->mlx, mlx->mlx_win, revidle[y].image,
			((SCREENWIDTH - 128) / 2), ((SCREENHEIGHT - 64) / 2));
		mlx_put_image_to_window(mlx->mlx, mlx->mlx_win, idle[y].image,
			((SCREENWIDTH + 32) / 2), ((SCREENHEIGHT - 64) / 2));
		mlx_put_image_to_window(mlx->mlx, mlx->mlx_win, revrun[i].image,
			((SCREENWIDTH - 256) / 2), ((SCREENHEIGHT - 64) / 2));
		mlx_put_image_to_window(mlx->mlx, mlx->mlx_win, run[i].image,
			((SCREENWIDTH + 160) / 2), ((SCREENHEIGHT - 64) / 2));
		i = (i + 1) % 6;
		y = (y + 1) % 9;
		usleep(250000);
	}
}

void	load_background(t_mlx *mlx, t_img *background)
{
	background->image = mlx_xpm_file_to_image(mlx->mlx, "./img/grass.xpm",
		&background->img_width, &background->img_height);
	if (!background->image)
	{
    	write(2, "Error: failed to load XPM\n", 26);
    	return ;
	}
	background->pixels = mlx_get_data_addr(background->image, &background->bits_per_pixel,
		&background->line_length, &background->endian);
}

t_img	make_frame(t_mlx *mlx, t_img *perso, int px, int py, t_img *bg)
{
	int		x;
	int		y;
	(void)perso, (void)px, (void)py;
	int		src_pixel;
	int		dst_pixel;
	t_img	frame;
	// copy bg to frame
	y = 0;
	frame.image = mlx_new_image(mlx->mlx, SCREENWIDTH, SCREENHEIGHT);
	frame.pixels = mlx_get_data_addr(frame.image,
		&frame.bits_per_pixel, &frame.line_length, &frame.endian);
	while (y < SCREENHEIGHT)
	{
		x = 0;
		while (x < SCREENWIDTH)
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
			src_pixel = (y * perso->line_length) + x * (perso->bits_per_pixel / 8);
			if (get_pixel_color(perso, x, y) != 0xFF00FF)
			{
				dst_pixel = ((y + py) * frame.line_length) + (x + px) * (frame.bits_per_pixel / 8);
				*(int *)(frame.pixels + dst_pixel) = *(int *)(perso->pixels + src_pixel);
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
	{
		exit (0);
	}
	else if (keycode == KEY_UP || keycode == KEY_W)
	{
		// move_up
		player->down = 0;
		player->up = 1;
	}
	else if (keycode == KEY_LEFT || keycode == KEY_A)
	{
		// move_left
		player->right = 0;
		player->left = 1;
		player->rev = 1;
	}
	else if (keycode == KEY_DOWN || keycode == KEY_S)
	{
		// move_down
		player->up = 0;
		player->down = 1;
	}
	else if (keycode == KEY_RIGHT || keycode == KEY_D)
	{
		// move_right
		player->left = 0;
		player->right = 1;
		player->rev = 0;
	}
	else
		printf("Keyboard: unknown key pressed (%d).\n", keycode);
	return (0);
}

int	key_up(int keycode, t_move *player)
{
	if (keycode == KEY_UP || keycode == KEY_W)
	{
		// move_up
		player->up = 0;
	}
	else if (keycode == KEY_LEFT || keycode == KEY_A)
	{
		// move_left
		player->left = 0;
	}
	else if (keycode == KEY_DOWN || keycode == KEY_S)
	{
		// move_down
		player->down = 0;
	}
	else if (keycode == KEY_RIGHT || keycode == KEY_D)
	{
		// move_right
		player->right = 0;
	}
	else
		printf("Keyboard: unknown key released (%d).\n", keycode);
	return (0);
}

void	test_animation2(t_mlx *mlx, t_img *animation, t_img *background, t_move *player)
{
	// int		i;
	int		y;
	t_img	screen;

	// i = 0;
	y = 0;
	// instead of test_animation,
	// trying to animate via copying everything in 1 image
	// instead of puting everything to sceen with differants images
	while (1)
	{
		screen = make_frame(mlx, &animation[y], 300 + (100 * player->left) - (100 * player->right), 300, background);
		mlx_clear_window(mlx->mlx, mlx->mlx_win);
		mlx_put_image_to_window(mlx->mlx, mlx->mlx_win, screen.image, 0, 0);
		// i = (i + 1) % 6;
		y = (y + 1) % 9;
		mlx_hook(mlx->mlx_win, ON_KEYDOWN, 1L << 0, key_down, player);
		mlx_hook(mlx->mlx_win, ON_KEYDOWN, 1L << 1, key_up, player);
		mlx_loop(mlx->mlx);
		usleep(250000);
		mlx_destroy_image(mlx->mlx, screen.image);
	}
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

void	init_player(t_move  *player)
{
	player->up = 0;
	player->down = 0;
	player->left = 0;
	player->right = 0;
	player->rev = 0;
	player->is_moving = 0;
}

bool	is_valid_chars(char **map)
{
	int	i;
	int	j;

	i = 0;
	while (map[i])
	{
		j = 0;
		while(map[i][j])
		{
			if (map[i][j] != '1' && map[i][j] != '0' && map[i][j] != 'C'
				&& map[i][j] != 'P' && map[i][j] != 'E')
				return (0);
			++j;
		}
		++i;
	}
	return (1);
}

int	main(int argc, char **argv)
{
	// t_mlx	mlx;
	// t_img	idleframes[9];
	// t_img	revidleframes[9];
	// t_img	runframes[6];
	// t_img	revrunframes[6];
	// t_img	background;
	// t_move	player;
	char	**map;
	int		pce[3];
	int		count;

	if (argc != 2)
		return (1);
	if (!is_valid_path(argv[1]))
		return (1);	
	count = count_lines(argv[1]);
	if (count < 3)
		return (1);
	map = malloc(sizeof(char *) * (count + 1));
	copy_map(map, argv[1]);
	if (!is_only_walls(map[0]) || !is_only_walls(map[count - 1]))
	{
		printf("first/last line not only walls.\n");
		free_tab(map);
		return (1);
	}
	if (!is_same_lenght(map))
	{
		printf("not all lines len are the same.\n");
		free_tab(map);
		return (1);
	}
	if (!is_only_walls_but_vertical(map))
	{
		printf("not all lines start/finish with walls.\n");
		free_tab(map);
		return (1);
	}
	if (!is_valid_chars(map))
	{
		printf("invalid char in map.\n");
		free_tab(map);
		return (1);
	}
	count_pce(map, (int *)pce);
	if (!is_valid_pce((int *)pce))
	{
		printf("invalid amount of P,C,E.\n");
		free_tab(map);
		return (1);
	}


	// show map 
	count = 0;
	while (map[count])
	{
		printf("map: \'%s\'\n",  map[count]);
		++count;
	}

	
	// init_player(&player);
	// init_mlx(&mlx);
	// load_animations(&mlx, idleframes, revidleframes, runframes, revrunframes);
	// load_background(&mlx, &background);
	
	// // anime loop
	
	// test_animation2(&mlx, idleframes, &background, &player);
	// mlx_hook(mlx.mlx_win, ON_KEYDOWN, 1L << 0, key_down, &player);
	// mlx_loop_hook(mlx.mlx, render_loop, &player);
	free_tab(map);
	// (void) idleframes;
	// (void) runframes;
	// (void) revidleframes;
	// (void) revrunframes;
	// (void) background;
	// (void) player;
	// (void) mlx;
	return (0);
}
