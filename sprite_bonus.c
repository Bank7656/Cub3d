/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   sprite_bonus.c                                     :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: pukchayn <pukchayn@student.42.fr>          +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2026/12/10 15:00:00 by pukchayn          #+#    #+#             */
/*   Updated: 2026/12/10 15:00:00 by pukchayn         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "cub3d_bonus.h"

static int	count_sprites(t_game *g);
static void	set_sprites_pos(t_bonus *b);

void	init_sprites(t_bonus *b)
{
	b->sprite_amount = count_sprites(&b->game);
	if (b->sprite_amount == 0)
		return ;
	b->sprites = ft_calloc(b->sprite_amount, sizeof(t_sprite));
	if (!b->sprites)
		error_exit_bonus(b, "Cannot Malloc");
	b->sprite_texture = mlx_load_png(SPRITE_PATH);
	if (!b->sprite_texture)
		error_exit_bonus(b, mlx_strerror(mlx_errno));
	set_sprites_pos(b);
}

static int	count_sprites(t_game *g)
{
	int	x;
	int	y;
	int	count;

	y = 0;
	count = 0;
	while (y < g->map_height)
	{
		x = 0;
		while (x < g->map_width)
		{
			if (g->map[y][x] == 'M')
				count++;
			x++;
		}
		y++;
	}
	return (count);
}

static void	set_sprites_pos(t_bonus *b)
{
	int	x;
	int	y;
	int	i;

	y = 0;
	i = 0;
	while (y < b->game.map_height)
	{
		x = 0;
		while (x < b->game.map_width)
		{
			if (b->game.map[y][x] == 'M')
			{
				b->sprites[i].pos.x = x + 0.5;
				b->sprites[i].pos.y = y + 0.5;
				i++;
			}
			x++;
		}
		y++;
	}
}

void	refresh_sprites(t_bonus *b)
{
	t_player	*p;
	t_sprite	*s;
	int			i;

	p = &b->game.player;
	i = 0;
	while (i < b->sprite_amount)
	{
		s = &b->sprites[i];
		s->rel.x = s->pos.x - p->pos.x;
		s->rel.y = s->pos.y - p->pos.y;
		s->forward = s->rel.x * p->dir.x + s->rel.y * p->dir.y;
		i++;
	}
}

/* farthest first, so that near sprites are painted over far ones */
void	sort_sprites(t_bonus *b)
{
	t_sprite	tmp;
	int			i;
	int			end;

	end = b->sprite_amount - 1;
	while (end > 0)
	{
		i = 0;
		while (i < end)
		{
			if (b->sprites[i].forward < b->sprites[i + 1].forward)
			{
				tmp = b->sprites[i];
				b->sprites[i] = b->sprites[i + 1];
				b->sprites[i + 1] = tmp;
			}
			i++;
		}
		end--;
	}
}
