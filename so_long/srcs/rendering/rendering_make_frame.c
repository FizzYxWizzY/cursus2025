/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   rendering_make_frame.c                             :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: miflury <miflury@student.42lausanne.ch>    +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2026/05/06 19:14:13 by miflury           #+#    #+#             */
/*   Updated: 2026/05/07 18:30:07 by miflury          ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "../../includes/so_long.h"

void	render_player(t_game *g, t_img *f, t_img *perso)
{
	int	x;
	int	y;
	int	src_pixel;
	int	dst_pixel;

	y = 0;
	while (y < 64)
	{
		x = 0;
		while (x < 64)
		{
			if (get_pixel_color(perso, x, y) != 0xFF00FF)
			{
				src_pixel = (y * perso->l_len)
					+ x * (perso->bpp / 8);
				dst_pixel = ((y + g->player.y - g->cam.y) * f->l_len)
					+ (x + g->player.x - g->cam.x) * (f->bpp / 8);
				*(int *)(f->pixels + dst_pixel)
					= *(int *)(perso->pixels + src_pixel);
			}
			++x;
		}
		++y;
	}
}

t_img	make_frame(t_game *game, t_img *perso)
{
	t_img	frame;
	t_anim	anim;

	init_frame(game, &frame, &anim);
	render_background_with_overlays(game, &frame, &anim);
	render_player(game, &frame, perso);
	return (frame);
}
