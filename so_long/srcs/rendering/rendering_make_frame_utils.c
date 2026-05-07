/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   rendering_make_frame_utils.c                       :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: miflury <miflury@student.42lausanne.ch>    +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2026/05/07 18:26:56 by miflury           #+#    #+#             */
/*   Updated: 2026/05/07 18:27:35 by miflury          ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "../../includes/so_long.h"

void	init_frame(t_game *game, t_img *frame, t_anim *anim)
{
	struct timeval	now;
	long			time_ms;

	gettimeofday(&now, NULL);
	time_ms = (now.tv_sec * 1000) + (now.tv_usec / 1000);
	anim->coin_frame_idx = (time_ms / 150) % 6;
	anim->float_offset_y = (int)(sin(time_ms / 300.0) * 6.0);
	frame->image = mlx_new_image(game->mlx.mlx,
			game->cam.width, game->cam.height);
	frame->pixels = mlx_get_data_addr(frame->image,
			&frame->bpp, &frame->l_len, &frame->endian);
}

void	copy_background_pixel(t_game *game, t_img *frame, int x, int y)
{
	int	src_pixel;
	int	dst_pixel;

	src_pixel = ((y + game->cam.y) * game->background.l_len)
		+ ((x + game->cam.x) * (game->background.bpp / 8));
	dst_pixel = (y * frame->l_len) + (x * (frame->bpp / 8));
	*(int *)(frame->pixels + dst_pixel)
		= *(int *)(game->background.pixels + src_pixel);
}

void	render_coin_overlay(t_game *g, t_img *f, int xy[2], t_anim *anim)
{
	int		cxy[2];
	int		img_xy[2];
	int		start_xy[2];
	int		cp_dst_pixel[2];
	t_img	*c_frame;

	cxy[0] = (xy[0] + g->cam.x) % 64;
	cxy[1] = (xy[1] + g->cam.y) % 64;
	c_frame = &g->coin[anim->coin_frame_idx];
	start_xy[0] = (64 - c_frame->img_width) / 2;
	start_xy[1] = ((64 - c_frame->img_height) / 2) + anim->float_offset_y;
	cp_dst_pixel[1] = (xy[1] * f->l_len) + (xy[0] * (f->bpp / 8));
	if (cxy[0] >= start_xy[0] && cxy[0] < start_xy[0] + c_frame->img_width
		&& cxy[1] >= start_xy[1] && cxy[1] < start_xy[1] + c_frame->img_height)
	{
		img_xy[0] = cxy[0] - start_xy[0];
		img_xy[1] = cxy[1] - start_xy[1];
		cp_dst_pixel[0] = (img_xy[1] * c_frame->l_len)
			+ img_xy[0] * (c_frame->bpp / 8);
		if (get_pixel_color(c_frame, img_xy[0], img_xy[1]) != 0xFF00FF)
			*(int *)(f->pixels + cp_dst_pixel[1])
				= *(int *)(c_frame->pixels + cp_dst_pixel[0]);
	}
}

void	render_portal_overlay(t_game *g, t_img *f, int xy[2], t_anim *anim)
{
	int		cxy[2];
	int		p_idx;
	int		cp;
	int		dst_pixel;
	t_img	*p_frame;

	cxy[0] = (xy[0] + g->cam.x) % 64;
	cxy[1] = (xy[1] + g->cam.y) % 64;
	if (g->coins_collected == g->coins_total)
		p_idx = anim->coin_frame_idx;
	else
		p_idx = 0;
	p_frame = &g->portal[p_idx];
	cp = (cxy[1] * p_frame->l_len)
		+ cxy[0] * (p_frame->bpp / 8);
	dst_pixel = (xy[1] * f->l_len) + (xy[0] * (f->bpp / 8));
	if (get_pixel_color(p_frame, cxy[0], cxy[1]) != 0xFF00FF)
		*(int *)(f->pixels + dst_pixel) = *(int *)(p_frame->pixels + cp);
}

void	render_background_with_overlays(t_game *g, t_img *frame, t_anim *anim)
{
	int		xy[2];
	char	tile;

	xy[1] = 0;
	while (xy[1] < g->cam.height)
	{
		xy[0] = 0;
		while (xy[0] < g->cam.width)
		{
			copy_background_pixel(g, frame, xy[0], xy[1]);
			tile = g->map[(xy[1] + g->cam.y) / 64]
			[(xy[0] + g->cam.x) / 64];
			if (tile == 'C')
				render_coin_overlay(g, frame, xy, anim);
			else if (tile == 'E')
				render_portal_overlay(g, frame, xy, anim);
			++xy[0];
		}
		++xy[1];
	}
}
