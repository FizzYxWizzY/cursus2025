/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   rendering_build_stage.c                            :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: miflury <miflury@student.42lausanne.ch>    +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2026/05/06 19:01:32 by miflury           #+#    #+#             */
/*   Updated: 2026/05/07 18:17:29 by miflury          ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "../../includes/so_long.h"

// void	load_images(t_game *game, t_img *ground, t_img *wall)
// {
// 	ground->image = mlx_xpm_file_to_image(game->mlx.mlx,
// 			"./img/Wooden_Floor_64x64.xpm",
// 			&ground->img_width, &ground->img_height);
// 	if (!ground->image)
// 	{
// 		write(2, "Error: failed to load XPM\n", 26);
// 		return ;
// 	}
// 	ground->pixels = mlx_get_data_addr(ground->image, &ground->bpp,
// 			&ground->l_len, &ground->endian);
// 	wall->image = mlx_xpm_file_to_image(game->mlx.mlx, "./img/Water_64x64.xpm",
// 			&wall->img_width, &wall->img_height);
// 	if (!wall->image)
// 	{
// 		write(2, "Error: failed to load XPM\n", 26);
// 		mlx_destroy_image(game->mlx.mlx, ground->image);
// 		return ;
// 	}
// 	wall->pixels = mlx_get_data_addr(wall->image, &wall->bpp,
// 			&wall->l_len, &wall->endian);
// }

// void	create_background(t_game *game)
// {
// 	int	x;
// 	int	y;

// 	x = ft_strlen(game->map[0]);
// 	y = 0;
// 	while (game->map[y])
// 		++y;
// 	game->background.img_height = y * 64;
// 	game->background.img_width = x * 64;
// 	game->background.image = mlx_new_image(game->mlx.mlx, x * 64, y * 64);
// 	if (!game->background.image)
// 	{
// 		write(2, "Error: failed to load XPM\n", 26);
// 		return ;
// 	}
// 	game->background.pixels = mlx_get_data_addr(game->background.image,
// 			&game->background.bpp,
// 			&game->background.l_len, &game->background.endian);
// }

// void	render_pixel(t_game *game, t_img *ground, t_img *wall, int *xy)
// {
// 	char	tile;
// 	int		src_pixel;
// 	int		dst_pixel;

// 	tile = game->map[xy[1] / 64][xy[0] / 64];
// 	if (tile == '0' || tile == 'P' || tile == 'C' || tile == 'E')
// 	{
// 		src_pixel = ((xy[1] % 64) * ground->l_len)
// 			+ ((xy[0] % 64) * (ground->bpp / 8));
// 		dst_pixel = (xy[1] * game->background.l_len)
// 			+ (xy[0] * (game->background.bpp / 8));
// 		*(int *)(game->background.pixels + dst_pixel)
// 			= *(int *)(ground->pixels + src_pixel);
// 		if (tile == 'C' && xy[0] % 64 == 0 && xy[1] % 64 == 0)
// 			game->coins_total++;
// 	}
// 	else if (tile == '1')
// 	{
// 		src_pixel = ((xy[1] % 64) * wall->l_len)
// 			+ ((xy[0] % 64) * (wall->bpp / 8));
// 		dst_pixel = (xy[1] * game->background.l_len)
// 			+ (xy[0] * (game->background.bpp / 8));
// 		*(int *)(game->background.pixels + dst_pixel)
// 			= *(int *)(wall->pixels + src_pixel);
// 	}
// }

// void	render_background(t_game *game, t_img *ground, t_img *wall)
// {
// 	int	xy[2];

// 	xy[1] = 0;
// 	while (xy[1] < game->background.img_height)
// 	{
// 		xy[0] = 0;
// 		while (xy[0] < game->background.img_width)
// 		{
// 			render_pixel(game, ground, wall, xy);
// 			++xy[0];
// 		}
// 		++xy[1];
// 	}
// }

// void	cleanup_images(t_game *game, t_img *ground, t_img *wall)
// {
// 	mlx_destroy_image(game->mlx.mlx, ground->image);
// 	mlx_destroy_image(game->mlx.mlx, wall->image);
// }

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
