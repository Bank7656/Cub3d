/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   parse_map.c                                        :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: thacharo <thacharo@student.42.fr>          +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2026/09/18 15:42:43 by thacharo          #+#    #+#             */
/*   Updated: 2026/09/18 15:50:08 by thacharo         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "cub3d.h"

static int	is_open_cell(t_game *g, int x, int y);

int	map_checker(t_game *g)
{
	int	i;
	int	map_start;

	i = 0;
	while (g->lines[i] != NULL)
	{
		if (g->lines[i][0] == '\0')
		{
			i++;
			continue ;
		}
		if (is_all_values_parse(g))
			break ;
		parse_line(g, g->lines[i]);
		i++;
	}
	map_start = i;
	if (!check_no_blank_lines(g->lines, map_start))
		error_exit(g, "Map incomplete");
	if (!check_map_character(g->lines, map_start))
		error_exit(g, "Invalid character");
	if (!get_map_dimension(g, g->lines, map_start))
		error_exit(g, "Map Error");
	return (map_start);
}

void	check_map_border(t_game *g)
{
	int	x;
	int	y;

	y = 0;
	while (y < g->map_height)
	{
		x = 0;
		while (x < g->map_width)
		{
			if (is_open_cell(g, x, y))
				error_exit(g, "Map is not enclosed with the wall");
			x++;
		}
		y++;
	}
}

int	get_map_dimension(t_game *g, char **lines, int idx)
{
	int	len;

	g->map_width = 0;
	g->map_height = 0;
	while (lines[idx] != NULL)
	{
		len = ft_strlen(lines[idx]);
		if (len > g->map_width)
			g->map_width = len;
		g->map_height++;
		idx++;
	}
	if (g->map_width == 0)
		return (0);
	return (1);
}

void	load_map(t_game *g, char **lines, int idx)
{
	int		i;
	int		j;

	i = 0;
	g->map = (char **)ft_calloc(g->map_height + 1, sizeof(char *));
	if (!g->map)
		error_exit(g, "Cannot Malloc");
	while (lines[idx] != NULL)
	{
		j = 0;
		g->map[i] = (char *)ft_calloc(g->map_width + 1, sizeof(char));
		if (!g->map[i])
			error_exit(g, "Cannot Malloc");
		while (lines[idx][j] != '\0')
		{
			g->map[i][j] = lines[idx][j];
			j++;
		}
		ft_memset(g->map[i] + j, ' ', g->map_width - j);
		i++;
		idx++;
	}
	g->map[i] = NULL;
}

/* a floor tile is open if it is on the edge of the map or touches a space */
static int	is_open_cell(t_game *g, int x, int y)
{
	if (g->map[y][x] == '1' || g->map[y][x] == ' ')
		return (0);
	if (x == 0 || y == 0 || x == g->map_width - 1 || y == g->map_height - 1)
		return (1);
	if (g->map[y][x - 1] == ' ' || g->map[y][x + 1] == ' ')
		return (1);
	if (g->map[y - 1][x] == ' ' || g->map[y + 1][x] == ' ')
		return (1);
	return (0);
}
