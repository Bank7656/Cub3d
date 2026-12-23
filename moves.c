/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   moves.c                                            :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: thacharo <thacharo@student.42.fr>          +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2026/08/29 18:28:59 by thacharo          #+#    #+#             */
/*   Updated: 2026/09/11 17:08:08 by thacharo         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "cub3d.h"

static void		try_move(t_game *g, int forward, int side, double speed);
static double	margin(double d, double m);
static int		is_walkable(t_game *g, double x, double y);
static void		rotate(t_player *p, double angle);

void	handle_input(t_game *g)
{
	double	speed;
	double	dt;
	int		forward;
	int		side;

	forward = 0;
	side = 0;
	dt = g->mlx->delta_time;
	if (dt > MAX_DELTA_TIME)
		dt = MAX_DELTA_TIME;
	speed = 3 * dt;
	if (mlx_is_key_down(g->mlx, MLX_KEY_W))
		forward += 1;
	if (mlx_is_key_down(g->mlx, MLX_KEY_S))
		forward -= 1;
	if (mlx_is_key_down(g->mlx, MLX_KEY_A))
		side -= 1;
	if (mlx_is_key_down(g->mlx, MLX_KEY_D))
		side += 1;
	try_move(g, forward, side, speed);
	if (mlx_is_key_down(g->mlx, MLX_KEY_LEFT))
		rotate(&g->player, -2 * dt);
	if (mlx_is_key_down(g->mlx, MLX_KEY_RIGHT))
		rotate(&g->player, 2 * dt);
}

static void	rotate(t_player *p, double angle)
{
	double	old_dir_x;
	double	old_plane_x;

	old_dir_x = p->dir.x;
	old_plane_x = p->plane.x;
	p->dir.x = p->dir.x * cos(angle) - p->dir.y * sin(angle);
	p->dir.y = old_dir_x * sin(angle) + p->dir.y * cos(angle);
	p->plane.x = p->plane.x * cos(angle) - p->plane.y * sin(angle);
	p->plane.y = old_plane_x * sin(angle) + p->plane.y * cos(angle);
}

/*
** add all pressed keys into one step, then check the walls once per axis
** right of the player is (-dir.y, dir.x): same way as the plane, but length 1
** a diagonal step is divided by sqrt(2), so it is not faster than a straight one
*/
static void	try_move(t_game *g, int forward, int side, double speed)
{
	t_vec	*pos;
	double	dx;
	double	dy;

	if (forward != 0 && side != 0)
		speed = speed / sqrt(2.0);
	dx = (g->player.dir.x * forward - g->player.dir.y * side) * speed;
	dy = (g->player.dir.y * forward + g->player.dir.x * side) * speed;
	pos = &g->player.pos;
	if (is_walkable(g, pos->x + dx + margin(dx, 0.2), pos->y))
		pos->x += dx;
	if (is_walkable(g, pos->x, pos->y + dy + margin(dy, 0.2)))
		pos->y += dy;
}

static int	is_walkable(t_game *g, double x, double y)
{
	char	c;

	if (x < 0 || y < 0 || x >= g->map_width || y >= g->map_height)
		return (0);
	c = g->map[(int)y][(int)x];
	if (c == '1' || c == ' ')
		return (0);
	return (1);
}

static double	margin(double d, double m)
{
	if (d > 0)
		return (m);
	if (d < 0)
		return (-m);
	else
		return (0);
}
