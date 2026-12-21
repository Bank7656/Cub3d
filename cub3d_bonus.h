/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   cub3d_bonus.h                                      :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: pukchayn <pukchayn@student.42.fr>          +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2026/12/10 15:00:00 by pukchayn          #+#    #+#             */
/*   Updated: 2026/12/10 15:00:00 by pukchayn         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#ifndef CUB3D_BONUS_H
# define CUB3D_BONUS_H

# include "cub3d.h"

# define SPRITE_PATH "Texture/winningsmile.png"
# define SPRITE_SIZE 1
# define SPRITE_FLOOR 0.6
# define SPRITE_MIN_DIST 0.05
# define CAMERA_HEIGHT 0.5
# define PLANE_LEN 0.66

/* rel = position relative to the player, forward = depth along player dir */
typedef struct s_sprite
{
	t_vec	pos;
	t_vec	rel;
	double	forward;
	double	width;
	double	height;
	int		start_x;
	int		start_y;
}	t_sprite;

/*
** wall_dist keeps the wall depth of each column, so walls can hide sprites
** tmp is the scratch array merge_sort needs (same size as sprites)
*/
typedef struct s_bonus
{
	t_game			game;
	t_sprite		*sprites;
	int				sprite_amount;
	mlx_texture_t	*sprite_texture;
	double			wall_dist[WIDTH];
	t_sprite		*tmp;
}	t_bonus;

void	init_sprites(t_bonus *b);
void	refresh_sprites(t_bonus *b);
void	draw_sprites(t_bonus *b);
void	merge_sort(t_sprite *sprites, int start, int end, t_sprite *tmp);

void	clear_bonus(t_bonus *b);
void	error_exit_bonus(t_bonus *b, const char *msg);

#endif
