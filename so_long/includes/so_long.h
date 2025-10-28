/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   so_long.h                                          :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: miflury <miflury@student.42lausanne.ch>    +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2025/10/13 23:07:15 by miflury           #+#    #+#             */
/*   Updated: 2025/10/28 15:50:12 by miflury          ###   ########.fr       */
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
	void		*mlx;
	void		*mlx_win;
}				t_mlx;


typedef struct s_img
{
	void		*image;
	char		*pixels;
	int			bits_per_pixel;
	int			line_length;
	int			endian;
	int			img_width;
	int			img_height;
}				t_img;

typedef struct s_move
{
	bool		is_moving;
	bool		rev;
	bool		up;
	bool		down;
	bool		left;
	bool		right;
}				t_move;

// utils

void	free_tab(char **tab);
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

// render


void	rendering(void);


#endif