/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   cub3d.h                                            :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: thacharo <thacharo@student.42.fr>          +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2026/09/18 15:51:06 by thacharo          #+#    #+#             */
/*   Updated: 2026/09/18 15:51:06 by thacharo         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#ifndef CUB3D_H
# define CUB3D_H

# include <fcntl.h>
# include <stdio.h>
# include <string.h>
# include <errno.h>
# include <math.h>

# include "libft/libft.h"
# include "MLX42/include/MLX42/MLX42.h"

# define EXIT_SUCCESS 0
# define EXIT_FAILURE 1

# define STDERR_FILENO 2

# define WIDTH 1280
# define HEIGHT 720

/* longest frame time used for one move, so a step stays far below one tile */
# define MAX_DELTA_TIME 0.05

/* length of the camera plane: 0.66 gives a field of view of about 66 degrees */
# define PLANE_LEN 0.66

typedef enum e_side
{
	NORTH,
	SOUTH,
	EAST,
	WEST
}	t_side;

typedef struct s_vec
{
	double	x;
	double	y;
}	t_vec;

typedef struct s_player
{
	t_vec	pos;
	t_vec	dir;
	t_vec	plane;
}	t_player;

typedef struct s_scene
{
	mlx_texture_t	*texture[4];
	uint32_t		floor;
	uint32_t		ceiling;
}	t_scene;

typedef struct s_tex
{
	int		x;
	int		y;
	double	step;
	double	pos;
}	t_tex;

/*
** dir        : this column's ray direction
** delta_dist : ray length per grid line
** side_dist  : ray length to next grid line
** side       : 0 = vertical face, 1 = horizontal
*/
typedef struct s_ray
{
	t_vec	dir;
	t_vec	delta_dist;
	t_vec	side_dist;
	int		map_x;
	int		map_y;
	int		step_x;
	int		step_y;
	int		side;
	int		hit;
	double	perp_wall_dist;
	int		line_height;
	int		draw_start;
	int		draw_end;
}	t_ray;

typedef struct s_game
{
	mlx_t		*mlx;
	mlx_image_t	*img;
	char		**lines;
	char		**map;
	int			map_width;
	int			map_height;
	t_player	player;
	t_scene		scene;
}	t_game;

int				init_player(t_game *g);
void			init_ray(t_game *g, t_ray *r, int x);

void			set_colour(t_game *g, char *line, uint32_t *scene);

void			draw_background(t_game *g);
void			draw_column(t_game *g, t_ray *r, int x);

uint32_t		get_texture_colour(mlx_texture_t *t, int x, int y);
mlx_texture_t	*get_texture_side(t_game *g, t_ray *r);
int				get_texture_x(t_game *g, t_ray *r, mlx_texture_t *t);

void			frame(void *param);
void			handle_input(t_game *g);
void			on_key(mlx_key_data_t key, void *param);

int				ft_isspace(int c);
int				free_arr(char **arr, int n);
int				is_wall(t_game *g, int x, int y);

char			**read_file(int fd);
int				is_valid_filename(char *name);
int				is_all_values_parse(t_game *g);
int				check_no_blank_lines(char **lines, int idx);
int				is_valid_map_character(char c);
int				check_map_character(char **lines, int idx);

int				map_checker(t_game *g);
void			check_map_border(t_game *g);
int				get_map_dimension(t_game *g, char **lines, int idx);
void			load_map(t_game *g, char **lines, int idx);

void			parse_line(t_game *g, char *line);
void			set_texture(t_game *g, char *path, int side);

void			clear_game(t_game *g);
void			clear_grid(char **map);
void			error_exit(t_game *g, const char *msg);

#endif
