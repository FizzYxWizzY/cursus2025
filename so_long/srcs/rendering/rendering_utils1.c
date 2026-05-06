/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   rendering_utils1.c                                 :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: miflury <miflury@student.42lausanne.ch>    +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2025/10/30 10:56:25 by miflury           #+#    #+#             */
/*   Updated: 2026/05/06 18:54:21 by miflury          ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "../../includes/so_long.h"

void	init_mlx(t_mlx *mlx, char **map, t_camera *cam)
{
	int	x;
	int	y;

	y = 0;
	x = ft_strlen(map[0]);
	while (map[y])
		++y;
	mlx->mlx = mlx_init();
	if (x > 10)
		x = 10;
	if (y > 10)
		y = 10;
	cam->height = y * 64;
	cam->width = x * 64;
	cam->offset_x = 0;
	cam->offset_y = 0;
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
	int		xy[2];
	int		src_x;
	int		src_pixel;
	int		dst_pixel;
	t_img	frame;

	xy[1] = 0;
	frame.image = mlx_new_image(mlx, fwidth, fheight);
	frame.pixels = mlx_get_data_addr(frame.image,
		&frame.bits_per_pixel, &frame.line_length, &frame.endian);
	src_x = findex * fwidth;
	while (xy[1] < fheight)
	{
		xy[0] = 0;
		while (xy[0] < fwidth)
		{
			src_pixel = (xy[1] * sheet->line_length) + (src_x + xy[0]) * (sheet->bits_per_pixel / 8);
			dst_pixel = (xy[1] * frame.line_length) + xy[0] * (frame.bits_per_pixel / 8);
			*(int *)(frame.pixels + dst_pixel) = *(int *)(sheet->pixels + src_pixel);
			++xy[0];
		}
		++xy[1];
	}
	return (frame);
}

t_img	get_revframe(void *mlx, t_img *sheet, int fwidth, int fheight, int findex)
{
	int		xy[2];
	int		src_x;
	int		src_pixel;
	int		dst_pixel;
	t_img	frame;

	xy[1] = 0;
	frame.image = mlx_new_image(mlx, fwidth, fheight);
	frame.pixels = mlx_get_data_addr(frame.image,
		&frame.bits_per_pixel, &frame.line_length, &frame.endian);
	src_x = findex * fwidth;
	while (xy[1] < fheight)
	{
		xy[0] = 0;
		while (xy[0] < fwidth)
		{
			src_pixel = (xy[1] * sheet->line_length) + (src_x + xy[0]) * (sheet->bits_per_pixel / 8);
			dst_pixel = (xy[1] * frame.line_length) + ((fwidth - 1) - xy[0]) * (frame.bits_per_pixel / 8);
			*(int *)(frame.pixels + dst_pixel) = *(int *)(sheet->pixels + src_pixel);
			++xy[0];
		}
		++xy[1];
	}
	return (frame);
}









void	load_animations(t_game *game)
{
	int		i;
	t_img	sprite;
	
	i = 0;
	sprite.image = mlx_xpm_file_to_image(game->mlx.mlx, "./img/FinnSprite64.xpm",
		&sprite.img_width, &sprite.img_height);
	if (!sprite.image)
    	return ((void)write(2, "Error: failed to load XPM\n", 26));
	sprite.pixels = mlx_get_data_addr(sprite.image, &sprite.bits_per_pixel,
		&sprite.line_length, &sprite.endian);
	while (i < 9)
	{
		game->idle[i] = get_frame(game->mlx.mlx, &sprite, 64, 64, i);
		game->revidle[i] = get_revframe(game->mlx.mlx, &sprite, 64, 64, i);
		++i;
	}
	while (i < 15)
	{
		game->run[i - 9] = get_frame(game->mlx.mlx, &sprite, 64, 64, i);
		game->revrun[i - 9] = get_revframe(game->mlx.mlx, &sprite, 64, 64, i);
		++i;
	}
	mlx_destroy_image(game->mlx.mlx, sprite.image);
	
	char *paths[6] = {"./img/coin/Coin1.xpm", "./img/coin/Coin2.xpm", "./img/coin/Coin3.xpm",
		"./img/coin/Coin4.xpm", "./img/coin/Coin5.xpm", "./img/coin/Coin6.xpm"};
	i = 0;
	while (i < 6)
	{
		game->coin[i].image = mlx_xpm_file_to_image(game->mlx.mlx, paths[i],
			&game->coin[i].img_width, &game->coin[i].img_height);
		if (game->coin[i].image)
			game->coin[i].pixels = mlx_get_data_addr(game->coin[i].image,
				&game->coin[i].bits_per_pixel, &game->coin[i].line_length, &game->coin[i].endian);
		++i;
	}

	t_img p_sheet;
	p_sheet.image = mlx_xpm_file_to_image(game->mlx.mlx, "./img/Portal_64x64.xpm", &p_sheet.img_width, &p_sheet.img_height);
	if (p_sheet.image)
	{
		p_sheet.pixels = mlx_get_data_addr(p_sheet.image, &p_sheet.bits_per_pixel, &p_sheet.line_length, &p_sheet.endian);
		i = 0;
		while (i < 6)
		{
			int col = i % 3;
			int row = i / 3;
			game->portal[i].image = mlx_new_image(game->mlx.mlx, 64, 64);
			if (game->portal[i].image)
			{
				game->portal[i].pixels = mlx_get_data_addr(game->portal[i].image, &game->portal[i].bits_per_pixel, &game->portal[i].line_length, &game->portal[i].endian);
				for (int y = 0; y < 64; y++)
				{
					for (int x = 0; x < 64; x++)
					{
						int src_x = (col * 64) + x;
						int src_y = (row * 64) + y;
						int src_p = (src_y * p_sheet.line_length) + src_x * (p_sheet.bits_per_pixel / 8);
						int dst_p = (y * game->portal[i].line_length) + x * (game->portal[i].bits_per_pixel / 8);
						// Initialize completely transparent for anything not copied
						int color = *(int *)(p_sheet.pixels + src_p);
						*(int *)(game->portal[i].pixels + dst_p) = color;
					}
				}
			}
			i++;
		}
		mlx_destroy_image(game->mlx.mlx, p_sheet.image);
	}
}
