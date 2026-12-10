/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   sprite_draw_bonus.c                                :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: pukchayn <pukchayn@student.42.fr>          +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2026/12/10 15:00:00 by pukchayn          #+#    #+#             */
/*   Updated: 2026/12/10 15:00:00 by pukchayn         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "cub3d_bonus.h"

static void	draw_sprite(t_bonus *b, t_sprite *s);
static void	draw_sprite_column(t_bonus *b, t_sprite *s, int x);
static void	put_sprite_pixel(t_bonus *b, t_sprite *s, int x, int y);

void	draw_sprites(t_bonus *b)
{
	int	i;

	i = 0;
	while (i < b->sprite_amount)
	{
		draw_sprite(b, &b->sprites[i]);
		i++;
	}
}

static void	draw_sprite(t_bonus *b, t_sprite *s)
{
	t_vec	*plane;
	double	side;
	double	screen_x;
	int		x;
	int		end;

	if (s->forward < SPRITE_MIN_DIST)
		return ;
	plane = &b->game.player.plane;
	side = (s->rel.x * plane->x + s->rel.y * plane->y) / PLANE_LEN;
	screen_x = (WIDTH / 2) * (1 + side / (s->forward * PLANE_LEN));
	s->width = b->sprite_texture->width * SPRITE_SIZE / s->forward;
	s->height = b->sprite_texture->height * SPRITE_SIZE / s->forward;
	s->start_x = screen_x - s->width / 2;
	s->start_y = HEIGHT / 2
		- (SPRITE_FLOOR - CAMERA_HEIGHT) * (HEIGHT / s->forward);
	end = screen_x + s->width / 2;
	if (end > WIDTH)
		end = WIDTH;
	x = s->start_x;
	if (x < 0)
		x = 0;
	while (x < end)
		draw_sprite_column(b, s, x++);
}

static void	draw_sprite_column(t_bonus *b, t_sprite *s, int x)
{
	int	y;
	int	end;

	if (s->forward >= b->wall_dist[x])
		return ;
	y = s->start_y;
	if (y < 0)
		y = 0;
	end = s->start_y + s->height;
	if (end > HEIGHT)
		end = HEIGHT;
	while (y < end)
	{
		put_sprite_pixel(b, s, x, y);
		y++;
	}
}

static void	put_sprite_pixel(t_bonus *b, t_sprite *s, int x, int y)
{
	mlx_texture_t	*t;
	uint32_t		colour;
	int				tex_x;
	int				tex_y;

	t = b->sprite_texture;
	tex_x = (x - s->start_x) * t->width / s->width;
	if (tex_x >= (int)t->width)
		tex_x = t->width - 1;
	tex_y = (y - s->start_y) * t->height / s->height;
	if (tex_y >= (int)t->height)
		tex_y = t->height - 1;
	colour = get_texture_colour(t, tex_x, tex_y);
	if ((colour & 0xFF) != 0)
		mlx_put_pixel(b->game.img, x, y, colour);
}
