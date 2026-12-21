/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   frame_bonus.c                                      :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: thacharo <thacharo@student.42.fr>          +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2026/12/10 15:00:00 by thacharo          #+#    #+#             */
/*   Updated: 2026/12/10 15:00:00 by thacharo         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "cub3d_bonus.h"

static void	render_column(t_bonus *b, int x);
static void	run_dda(t_game *g, t_ray *r);

void	frame(void *param)
{
	int		x;
	t_bonus	*b;

	b = (t_bonus *)param;
	draw_background(&b->game);
	handle_input(&b->game);
	x = 0;
	while (x < WIDTH)
	{
		render_column(b, x);
		x++;
	}
	refresh_sprites(b);
	merge_sort(b->sprites, 0, b->sprite_amount, b->tmp);
	draw_sprites(b);
}

static void	render_column(t_bonus *b, int x)
{
	t_ray	ray;

	init_ray(&b->game, &ray, x);
	run_dda(&b->game, &ray);
	draw_column(&b->game, &ray, x);
	b->wall_dist[x] = ray.perp_wall_dist;
}

static void	run_dda(t_game *g, t_ray *r)
{
	while (!r->hit)
	{
		if (r->side_dist.x < r->side_dist.y)
		{
			r->side_dist.x += r->delta_dist.x;
			r->map_x += r->step_x;
			r->side = 0;
		}
		else
		{
			r->side_dist.y += r->delta_dist.y;
			r->map_y += r->step_y;
			r->side = 1;
		}
		if (g->map[r->map_y][r->map_x] == '1')
			r->hit = 1;
	}
}
