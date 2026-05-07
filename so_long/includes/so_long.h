/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   so_long.h                                          :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: miflury <miflury@student.42lausanne.ch>    +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2025/10/13 23:07:15 by miflury           #+#    #+#             */
/*   Updated: 2026/05/07 18:33:05 by miflury          ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#ifndef SO_LONG_H
# define SO_LONG_H

# ifdef __APPLE__
#  include "../minilibx/macOS/mlx.h"
# else
#  include "../minilibx/linux/mlx.h"
# endif

# include <stdio.h>
# include <stdlib.h>
# include <unistd.h>
# include <fcntl.h>
# include <errno.h>
# include <limits.h>
# include <math.h>
# include <stdbool.h>
# include <sys/time.h>
# include "../libft/libft.h"
# include "../gnl/get_next_line.h"

# define SCREENWIDTH 600
# define SCREENHEIGHT 600

# ifdef __APPLE__
enum e_keys
{
	KEY_ESC = 53,
	KEY_W = 13,
	KEY_A = 0,
	KEY_S = 1,
	KEY_D = 2,
	KEY_UP = 126,
	KEY_DOWN = 125,
	KEY_LEFT = 123,
	KEY_RIGHT = 124,
};

enum e_events
{
	ON_KEYDOWN = 0,
	ON_KEYUP = 0,
	ON_MOUSEDOWN = 0,
	ON_MOUSEUP = 0,
	ON_MOUSEMOVE = 0,
	ON_EXPOSE = 0,
	ON_DESTROY = 0
};
# else
enum e_keys
{
	KEY_ESC = 65307,
	KEY_W = 119,
	KEY_A = 97,
	KEY_S = 115,
	KEY_D = 100,
	KEY_UP = 65362,
	KEY_DOWN = 65364,
	KEY_LEFT = 65361,
	KEY_RIGHT = 65363,
};

enum e_events
{
	ON_KEYDOWN = 2,
	ON_KEYUP = 3,
	ON_MOUSEDOWN = 4,
	ON_MOUSEUP = 5,
	ON_MOUSEMOVE = 6,
	ON_EXPOSE = 12,
	ON_DESTROY = 17
};
# endif

typedef struct s_mlx
{
	void	*mlx;
	void	*mlx_win;
}			t_mlx;

typedef struct s_img
{
	void	*image;
	char	*pixels;
	int		bpp;
	int		l_len;
	int		endian;
	int		img_width;
	int		img_height;
}			t_img;

typedef struct s_move
{
	int		steps;
	int		x;
	int		y;
	bool	is_moving;
	bool	rev;
	bool	up;
	bool	down;
	bool	left;
	bool	right;
}			t_move;

typedef struct s_camera
{
	int	width;
	int	height;
	int	x;
	int	y;

}			t_camera;

typedef struct s_game
{
    t_mlx		mlx;
	char		**map;
    t_img		idle[9];
    t_img		revidle[9];
    t_img		run[6];
    t_img		revrun[6];
    t_img       coin[6];
    t_img       portal[6];
    t_img		background;
    t_move		player;
	t_camera	cam;
    int			frame;
    int         coins_total;
    int         coins_collected;
}				t_game;

typedef struct s_anim
{
	int	coin_frame_idx;
	int	float_offset_y;
}		t_anim;

// utils

void	error(char *msg);
void	free_tab(char **tab);
void	init_player(t_move  *player, char **map);
int		get_pixel_color(t_img *img, int x, int y);

// parsing

char	**parsing(char *path);
int		count_lines(char *path);
void	copy_map(char **map, char *path);
void	count_pce(char **map, int *pce);
void	find_start(char **map, int *xy);
void	floodfill(char **map, int x, int y, int *pce);
bool	is_only_walls(char *line);
bool	is_only_walls_but_vertical(char **map);
bool	is_same_lenght(char **map);
bool	is_valid_pce(int *pce);
bool	is_valid_path(char *path);
bool	is_valid_chars(char **map);

// rendering

void	rendering(t_game *game);
void	init_mlx(t_mlx *mlx, char **map, t_camera *cam);
t_img	get_frame(void *mlx, t_img *sheet, int fwidthheight[2], int findex);
t_img	get_revframe(void *mlx, t_img *sheet, int fwidthheight[2], int findex);
void	load_animations(t_game *game);
t_img	make_frame(t_game *game, t_img *perso);
void	build_stage(t_game *game);
int		update_game(t_game *game);
int		clean_exit(t_game *game);
void	load_images(t_game *game, t_img *ground, t_img *wall);
void	create_background(t_game *game);
void	render_pixel(t_game *game, t_img *ground, t_img *wall, int *xy);
void	render_background(t_game *game, t_img *ground, t_img *wall);
void	cleanup_images(t_game *game, t_img *ground, t_img *wall);
void	load_player_sprite(t_game *game, t_img *sprite);
void	load_player_animations(t_game *game, t_img *sprite);
void	load_coin_animations(t_game *g);
void	load_portal_sheet(t_game *game, t_img *p_sheet);
void	init_portal_frame(t_game *g, int i);
void	init_frame(t_game *game, t_img *frame, t_anim *anim);
void	copy_background_pixel(t_game *game, t_img *frame, int x, int y);
void	render_coin_overlay(t_game *g, t_img *f, int xy[2], t_anim *anim);
void	render_portal_overlay(t_game *g, t_img *f, int xy[2], t_anim *anim);
void	render_background_with_overlays(t_game *g, t_img *frame, t_anim *anim);
int		should_update_frame(long *last_frame, long now_ms);
void	update_animation(t_game *game, long *last_anim, long now_ms);
void	move_player(t_game *game);
void	update_camera(t_game *game);
void	check_interactions(t_game *g);

// key handling

int		key_down(int keycode, t_game *game);
int		key_up(int keycode, t_move *player);

#endif