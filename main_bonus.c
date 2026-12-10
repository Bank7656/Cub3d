/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   main_bonus.c                                       :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: thacharo <thacharo@student.42.fr>          +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2026/12/10 15:00:00 by thacharo          #+#    #+#             */
/*   Updated: 2026/12/10 15:00:00 by thacharo         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "cub3d_bonus.h"

static void	parse_cub_file(t_game *g, char *filename);
static void	load_scene(t_bonus *b, char *filename);
static void	start_mlx(t_bonus *b);

int	main(int argc, char **argv)
{
	t_bonus	b;

	if (argc != 2)
	{
		printf("Usage: ./cub3d_bonus filename.cub\n");
		return (EXIT_FAILURE);
	}
	ft_bzero(&b, sizeof(t_bonus));
	load_scene(&b, argv[1]);
	start_mlx(&b);
	mlx_loop_hook(b.game.mlx, frame, &b);
	mlx_key_hook(b.game.mlx, on_key, &b.game);
	mlx_loop(b.game.mlx);
	clear_bonus(&b);
	clear_game(&b.game);
	return (EXIT_SUCCESS);
}

static void	parse_cub_file(t_game *g, char *filename)
{
	int	fd;

	if (!is_valid_filename(filename))
		error_exit(g, "Need to use .cub file");
	fd = open(filename, O_RDONLY);
	if (fd < 0)
		error_exit(g, "Cannot open .cub file");
	g->lines = read_file(fd);
	close(fd);
	if (!g->lines)
		error_exit(g, "Cannot open .cub file");
}

static void	load_scene(t_bonus *b, char *filename)
{
	t_game	*g;
	int		map_start;

	g = &b->game;
	parse_cub_file(g, filename);
	map_start = map_checker(g);
	load_map(g, g->lines, map_start);
	if (init_player(g) != 1)
		error_exit(g, "Map must have exactly one player");
	check_map_border(g);
	init_sprites(b);
}

static void	start_mlx(t_bonus *b)
{
	t_game	*g;

	g = &b->game;
	g->mlx = mlx_init(WIDTH, HEIGHT, "cub3D", false);
	if (!g->mlx)
		error_exit_bonus(b, mlx_strerror(mlx_errno));
	g->img = mlx_new_image(g->mlx, WIDTH, HEIGHT);
	if (!g->img || mlx_image_to_window(g->mlx, g->img, 0, 0) == -1)
		error_exit_bonus(b, mlx_strerror(mlx_errno));
}

void	error_exit(t_game *g, const char *msg)
{
	write(STDERR_FILENO, "Error\n", 6);
	write(STDERR_FILENO, msg, ft_strlen(msg));
	write(STDERR_FILENO, "\n", 1);
	clear_game(g);
	exit(EXIT_FAILURE);
}
