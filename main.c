/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   main.c                                             :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: jinxu <jinxu@student.hive.fi>              +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2025/08/10 21:55:14 by jinxu             #+#    #+#             */
/*   Updated: 2025/08/12 21:50:40 by jinxu            ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "so_long.h"

void	check_filename(const char *filename)
{
	size_t	len;

	len = ft_strlen(filename);
	if (len < 4 || ft_strcmp(filename + len - 4, ".ber") != 0)
	{
		ft_printf("Invalid map filename\n");
		exit(EXIT_FAILURE);
	}
}

void	init_game(t_game *g)
{
	int		x;
	int		y;
	char	c;

	g->moves = 0;
	y = -1;
	while (++y < g->map_height)
	{
		x = -1;
		while (++x < g->map_width)
		{
			c = g->map[y][x];
			if (c == 'P')
			{
				g->player_x = x;
				g->player_y = y;
			}
			else if (c == 'E')
			{
				g->exit_x = x;
				g->exit_y = y;
			}
		}
	}
}

void	load_map_check(t_game *game, const char *map_file)
{
	if (load_map(game, map_file))
		handle_error(game, "Map loading error", 0);
	if (!game->map ||!game->map[0])
		handle_error(game, "Empty map", 1);
	if (validate_map(game))
		handle_error(game, "Map design error", 1);
	if (check_path(game))
		handle_error(game, "Map path unreachable", 1);
}

int	main(int argc, char **argv)
{
	t_game	game;

	if (argc != 2)
		return (1);
	check_filename(argv[1]);
	load_map_check(&game, argv[1]);
	init_game(&game);
	game.mlx = mlx_init();
	if (!game.mlx)
		handle_error(&game, "MLX init failed", 1);
	game.win = mlx_new_window(game.mlx, game.map_width * TILE_SIZE,
			game.map_height * TILE_SIZE, "so_long!");
	if (!game.win)
		handle_error(&game, "Window creation failed", 1);
	if (load_images(&game))
		handle_error(&game, "Image loading failed", 1);
	draw_map(&game);
	mlx_hook(game.win, PRESS, PRESS_MASK, handle_key, &game);
	mlx_hook(game.win, DESTROY, DESTROY_MASK, ft_exit, &game);
	mlx_loop(game.mlx);
	return (0);
}
