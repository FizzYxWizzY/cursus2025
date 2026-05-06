/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   rendering_load_animations.c                        :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: miflury <miflury@student.42lausanne.ch>    +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2026/05/06 22:32:17 by miflury           #+#    #+#             */
/*   Updated: 2026/05/06 23:53:29 by miflury          ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "../../includes/so_long.h"

void	load_player_sprite(t_game *game, t_img *sprite)
{
	sprite->image = mlx_xpm_file_to_image(game->mlx.mlx,
		"./img/FinnSprite64.xpm",
		&sprite->img_width, &sprite->img_height);
	if (!sprite->image)
		return (write(2, "Error: failed to load XPM\n", 26), exit(1));
	sprite->pixels = mlx_get_data_addr(sprite->image, &sprite->bpp,
		&sprite->l_len, &sprite->endian);
}

void	load_player_animations(t_game *game, t_img *sprite)
{
	int	i;

	i = 0;
	while (i < 9)
	{
		game->idle[i] = get_frame(game->mlx.mlx, sprite, 64, 64, i);
		game->revidle[i] = get_revframe(game->mlx.mlx, sprite, 64, 64, i);
		++i;
	}
	while (i < 15)
	{
		game->run[i - 9] = get_frame(game->mlx.mlx, sprite, 64, 64, i);
		game->revrun[i - 9] = get_revframe(game->mlx.mlx, sprite, 64, 64, i);
		++i;
	}
	mlx_destroy_image(game->mlx.mlx, sprite->image);
}

void	load_coin_animations(t_game *g)
{
	char	*paths[6];
	int		i;

	paths[0] = "./img/coin/Coin1.xpm";
	paths[1] = "./img/coin/Coin2.xpm";
	paths[2] = "./img/coin/Coin3.xpm";
	paths[3] = "./img/coin/Coin4.xpm";
	paths[4] = "./img/coin/Coin5.xpm";
	paths[5] = "./img/coin/Coin6.xpm";
	i = 0;
	while (i < 6)
	{
		g->coin[i].image = mlx_xpm_file_to_image(g->mlx.mlx, paths[i],
			&g->coin[i].img_width, &g->coin[i].img_height);
		if (g->coin[i].image)
			g->coin[i].pixels = mlx_get_data_addr(g->coin[i].image,
				&g->coin[i].bpp, &g->coin[i].l_len, &g->coin[i].endian);
		++i;
	}
}

void	load_portal_sheet(t_game *game, t_img *p_sheet)
{
	p_sheet->image = mlx_xpm_file_to_image(game->mlx.mlx,
		"./img/Portal_64x64.xpm",
		&p_sheet->img_width, &p_sheet->img_height);
	if (p_sheet->image)
		p_sheet->pixels = mlx_get_data_addr(p_sheet->image, &p_sheet->bpp,
			&p_sheet->l_len, &p_sheet->endian);
}

void	init_portal_frame(t_game *g, int i)
{
	g->portal[i].image = mlx_new_image(g->mlx.mlx, 64, 64);
	if (g->portal[i].image)
		g->portal[i].pixels = mlx_get_data_addr(g->portal[i].image,
			&g->portal[i].bpp, &g->portal[i].l_len, &g->portal[i].endian);
}




void	copy_portal_pixels(t_game *g, t_img *p, int i)
{
	int	col;
	int	row;
	int	y;
	int	x;

	col = i % 3;
	row = i / 3;
	y = 0;
	while (y < 64)
	{
		x = 0;
		while (x < 64)
		{
			*(int *)(g->portal[i].pixels + (y * g->portal[i].l_len + x
				* (g->portal[i].bpp / 8))) = *(int *)(p->pixels
				+ ((row * 64 + y) * p->l_len + (col * 64 + x)
				* (p->bpp / 8)));
			++x;
		}
		++y;
	}
}

void	create_portal_frame(t_game *g, t_img *p_sheet, int i)
{
	init_portal_frame(g, i);
	if (g->portal[i].image)
		copy_portal_pixels(g, p_sheet, i);
}

void	load_portal_animations(t_game *g, t_img *p_sheet)
{
	int	i;

	i = 0;
	while (i < 6)
	{
		create_portal_frame(g, p_sheet, i);
		++i;
	}
	if (p_sheet->image)
		mlx_destroy_image(g->mlx.mlx, p_sheet->image);
}

void	load_animations(t_game *game)
{
	t_img	sprite;
	t_img	p_sheet;

	load_player_sprite(game, &sprite);
	load_player_animations(game, &sprite);
	load_coin_animations(game);
	load_portal_sheet(game, &p_sheet);
	load_portal_animations(game, &p_sheet);
}