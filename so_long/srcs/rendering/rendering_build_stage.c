/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   rendering_build_stage.c                            :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: miflury <miflury@student.42lausanne.ch>    +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2026/05/06 19:01:32 by miflury           #+#    #+#             */
/*   Updated: 2026/05/06 23:53:03 by miflury          ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "../../includes/so_long.h"

void	load_images(t_game *game, t_img *ground, t_img *wall)
{
	ground->image = mlx_xpm_file_to_image(game->mlx.mlx,
		"./img/Wooden_Floor_64x64.xpm",
		&ground->img_width, &ground->img_height);
	if (!ground->image)
	{
		write(2, "Error: failed to load XPM\n", 26);
		return ;
	}
	ground->pixels = mlx_get_data_addr(ground->image, &ground->bpp,
		&ground->l_len, &ground->endian);

	wall->image = mlx_xpm_file_to_image(game->mlx.mlx, "./img/Water_64x64.xpm",
		&wall->img_width, &wall->img_height);
	if (!wall->image)
	{
		write(2, "Error: failed to load XPM\n", 26);
		mlx_destroy_image(game->mlx.mlx, ground->image);
		return ;
	}
	wall->pixels = mlx_get_data_addr(wall->image, &wall->bpp,
		&wall->l_len, &wall->endian);
}

void	create_background(t_game *game)
{
	int	x;
	int	y;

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
	game->background.pixels = mlx_get_data_addr(game->background.image,
		&game->background.bpp,
		&game->background.l_len, &game->background.endian);
}

void	render_pixel(t_game *game, t_img *ground, t_img *wall, int x, int y)
{
	char	tile;
	int		src_pixel;
	int		dst_pixel;

	tile = game->map[y / 64][x / 64];
	if (tile == '0' || tile == 'P' || tile == 'C' || tile == 'E')
	{
		src_pixel = ((y % 64) * ground->l_len)
			+ ((x % 64) * (ground->bpp / 8));
		dst_pixel = (y * game->background.l_len)
			+ (x * (game->background.bpp / 8));
		*(int *)(game->background.pixels + dst_pixel)
			= *(int *)(ground->pixels + src_pixel);
		if (tile == 'C' && x % 64 == 0 && y % 64 == 0)
			game->coins_total++;
	}
	else if (tile == '1')
	{
		src_pixel = ((y % 64) * wall->l_len)
			+ ((x % 64) * (wall->bpp / 8));
		dst_pixel = (y * game->background.l_len)
			+ (x * (game->background.bpp / 8));
		*(int *)(game->background.pixels + dst_pixel)
			= *(int *)(wall->pixels + src_pixel);
	}
}

void	render_background(t_game *game, t_img *ground, t_img *wall)
{
	int	x;
	int	y;

	y = 0;
	while (y < game->background.img_height)
	{
		x = 0;
		while (x < game->background.img_width)
		{
			render_pixel(game, ground, wall, x, y);
			++x;
		}
		++y;
	}
}

void	cleanup_images(t_game *game, t_img *ground, t_img *wall)
{
	mlx_destroy_image(game->mlx.mlx, ground->image);
	mlx_destroy_image(game->mlx.mlx, wall->image);
}



void	build_stage(t_game *game)
{
	t_img	ground;
	t_img	wall;

	game->coins_total = 0;
	game->coins_collected = 0;
	load_images(game, &ground, &wall);
	create_background(game);
	render_background(game, &ground, &wall);
	cleanup_images(game, &ground, &wall);
}