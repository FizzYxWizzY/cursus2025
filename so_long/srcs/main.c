/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   main.c                                             :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: miflury <miflury@student.42lausanne.ch>    +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2025/10/13 23:06:18 by miflury           #+#    #+#             */
/*   Updated: 2025/10/16 17:10:26 by miflury          ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "../includes/so_long.h"

// img finn: 32x32 (x28frames) 896x32 idle: 0-8, run: 9-14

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
	frame.image = mlx_new_image(mlx, SCREENWIDTH, SCREENHEIGHT);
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
	// y = 0;
	// while (y < 64)
	// {
	// 	x = 0;
	// 	while (x < 64)
	// 	{
	// 		src_pixel = (y * perso->line_length) + x * (perso->bits_per_pixel / 8);
	// 		dst_pixel = ((y + py) * frame.line_length) + (x + px) * (frame.bits_per_pixel / 8);
	// 		*(int *)(frame.pixels + dst_pixel) = *(int *)(perso->pixels + src_pixel);
	// 		++x;
	// 	}
	// 	++y;
	// }
	return (frame);
}

void	test_animation2(t_mlx *mlx, t_img *idle, t_img *revidle, t_img *run, t_img *revrun, t_img *background)
{
	// int		i;
	int		y;
	t_img	screen;

	// i = 0;
	y = 0;
	(void)revidle;
	(void)run;
	(void)revrun;
	// instead of test_animation,
	// trying to animate via copying everything in 1 image
	// instead of puting everything to sceen with differants images
	while (1)
	{
		screen = make_frame(mlx, &idle[y], 300, 300, background);
		mlx_clear_window(mlx->mlx, mlx->mlx_win);
		mlx_put_image_to_window(mlx->mlx, mlx->mlx_win, screen.image, 0, 0);
		// i = (i + 1) % 6;
		y = (y + 1) % 9;
		usleep(250000);
		mlx_destroy_image(mlx->mlx, screen.image);
	}
}

int	main()
{
	t_mlx	mlx;
	t_img	idleframes[9];
	t_img	revidleframes[9];
	t_img	runframes[6];
	t_img	revrunframes[6];
	t_img	background;


	init_mlx(&mlx);
	
	load_animations(&mlx, idleframes, revidleframes, runframes, revrunframes);
	load_background(&mlx, &background);
	
	
	// idle anime loop
	// i = 0;
	// while (1)
	// {
	// 	mlx_clear_window(mlx.mlx, mlx.mlx_win);
	// 	mlx_put_image_to_window(mlx.mlx, mlx.mlx_win, revidleframes[i].image,
	// 		((SCREENWIDTH - 32) / 2), ((SCREENHEIGHT - 32) / 2));
	// 	i = (i + 1) % 9;
	// 	usleep(250000);
	// }
	
	// run anime loop
	// test_animation(&mlx, idleframes, revidleframes, runframes, revrunframes, &background);
	test_animation2(&mlx, idleframes, revidleframes, runframes, revrunframes, &background);
	// i = 0;
	// while (1)
	// {
	// 	mlx_clear_window(mlx.mlx, mlx.mlx_win);
	// 	mlx_put_image_to_window(mlx.mlx, mlx.mlx_win, revidleframes[i].image,
	// 		((SCREENWIDTH - 128) / 2), ((SCREENHEIGHT - 64) / 2));
	// 	mlx_put_image_to_window(mlx.mlx, mlx.mlx_win, idleframes[i].image,
	// 		((SCREENWIDTH + 32) / 2), ((SCREENHEIGHT - 64) / 2));
	// 	mlx_put_image_to_window(mlx.mlx, mlx.mlx_win, revrunframes[i].image,
	// 		((SCREENWIDTH - 256) / 2), ((SCREENHEIGHT - 64) / 2));
	// 	mlx_put_image_to_window(mlx.mlx, mlx.mlx_win, runframes[i].image,
	// 		((SCREENWIDTH + 160) / 2), ((SCREENHEIGHT - 64) / 2));
	// 	i = (i + 1) % 6;
	// 	usleep(250000);
	// }
	(void) idleframes;
	(void) runframes;
	(void) revidleframes;
	(void) revrunframes;
	return (0);
}
