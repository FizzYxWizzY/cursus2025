/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   rendering_load_animations_utils.c                  :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: miflury <miflury@student.42lausanne.ch>    +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2026/05/07 18:22:33 by miflury           #+#    #+#             */
/*   Updated: 2026/05/07 18:25:04 by miflury          ###   ########.fr       */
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
	int	wh[2];

	wh[0] = 64;
	wh[1] = 64;
	i = 0;
	while (i < 9)
	{
		game->idle[i] = get_frame(game->mlx.mlx, sprite, wh, i);
		game->revidle[i] = get_revframe(game->mlx.mlx, sprite, wh, i);
		++i;
	}
	while (i < 15)
	{
		game->run[i - 9] = get_frame(game->mlx.mlx, sprite, wh, i);
		game->revrun[i - 9] = get_revframe(game->mlx.mlx, sprite, wh, i);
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
