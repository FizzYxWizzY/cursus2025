/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   rendering_load_animations.c                        :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: miflury <miflury@student.42lausanne.ch>    +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2026/05/06 22:32:17 by miflury           #+#    #+#             */
/*   Updated: 2026/05/07 18:25:35 by miflury          ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "../../includes/so_long.h"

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
