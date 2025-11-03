/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   rendering_utils1.c                                 :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: miflury <miflury@student.42lausanne.ch>    +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2025/10/30 10:56:25 by miflury           #+#    #+#             */
/*   Updated: 2025/11/03 23:39:58 by miflury          ###   ########.fr       */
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
	if (x * 64 > 640)
		x = 10;
	if (y * 64 > 640)
		y = 10;
	cam->height = y * 64;
	cam->width = x * 64;
	cam->middle_x = cam->width / 2;
	cam->middle_y = cam->height / 2;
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
