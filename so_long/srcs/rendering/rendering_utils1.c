/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   rendering_utils1.c                                 :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: miflury <miflury@student.42lausanne.ch>    +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2025/10/30 10:56:25 by miflury           #+#    #+#             */
/*   Updated: 2026/05/06 23:49:03 by miflury          ###   ########.fr       */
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
	cam->x = 0;
	cam->y = 0;
	mlx->mlx_win = mlx_new_window(mlx->mlx, (x * 64), (y * 64), "So_Long");
}

int get_pixel_color(t_img *img, int x, int y)
{
    char	*p;

	p = img->pixels + (y * img->l_len + x * (img->bpp / 8));
    return (*(int *)p);
}

t_img	get_frame(void *mlx, t_img *sheet, int fwidth, int fheight, int findex)
{
	int		xy[2];
	int		src_x;
	int		srcp;
	int		dstp;
	t_img	frame;

	xy[1] = 0;
	frame.image = mlx_new_image(mlx, fwidth, fheight);
	frame.pixels = mlx_get_data_addr(frame.image,
		&frame.bpp, &frame.l_len, &frame.endian);
	src_x = findex * fwidth;
	while (xy[1] < fheight)
	{
		xy[0] = 0;
		while (xy[0] < fwidth)
		{
			srcp = (xy[1] * sheet->l_len) + (src_x + xy[0]) * (sheet->bpp / 8);
			dstp = (xy[1] * frame.l_len) + xy[0] * (frame.bpp / 8);
			*(int *)(frame.pixels + dstp) = *(int *)(sheet->pixels + srcp);
			++xy[0];
		}
		++xy[1];
	}
	return (frame);
}

t_img	get_revframe(void *mlx, t_img *sheet, int fw, int fh, int fi)
{
	int		xy[2];
	int		src_x;
	int		srcp;
	int		dstp;
	t_img	frame;

	xy[1] = 0;
	frame.image = mlx_new_image(mlx, fw, fh);
	frame.pixels = mlx_get_data_addr(frame.image,
		&frame.bpp, &frame.l_len, &frame.endian);
	src_x = fi * fw;
	while (xy[1] < fh)
	{
		xy[0] = 0;
		while (xy[0] < fw)
		{
			srcp = (xy[1] * sheet->l_len) + (src_x + xy[0]) * (sheet->bpp / 8);
			dstp = (xy[1] * frame.l_len) + ((fw - 1) - xy[0]) * (frame.bpp / 8);
			*(int *)(frame.pixels + dstp) = *(int *)(sheet->pixels + srcp);
			++xy[0];
		}
		++xy[1];
	}
	return (frame);
}
