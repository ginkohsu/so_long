/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   move.c                                             :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: jinxu <jinxu@student.hive.fi>              +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2025/08/11 22:46:28 by jinxu             #+#    #+#             */
/*   Updated: 2025/08/12 20:31:57 by jinxu            ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */
#include "so_long.h"

static int	is_move_valid(t_game *g, int x, int y)
{
	char	c;

	c = g->map[y][x];
	if (c == '0' || c == 'C' || c == 'E')
		return (1);
	else
		return (0);
}

static void	move_player(t_game *g, int x, int y)
{
	int	old_x;
	int	old_y;

	old_x = g->player_x;
	old_y = g->player_y;
	g->player_x = x;
	g->player_y = y;
	g->map[old_y][old_x] = '0';
	if (g->map[y][x] == 'C')
		g->collectibles--;
	g->map[y][x] = 'P';
	g->moves++;
}

static void	game_success(t_game *g)
{
	ft_printf("You won the game in %d moves!\n", g->moves);
	ft_exit(g);
}

static int	key_move(int keycode, t_game *g, int *new_x, int *new_y)
{
	if (keycode == KEY_W)
		(*new_y)--;
	else if (keycode == KEY_S)
		(*new_y)++;
	else if (keycode == KEY_A)
		(*new_x)--;
	else if (keycode == KEY_D)
		(*new_x)++;
	else if (keycode == KEY_ESC)
	{
		ft_exit(g);
		return (1);
	}
	else
		return (1);
	return (0);
}

int	handle_key(int keycode, t_game *g)
{
	int		new_x;
	int		new_y;
	char	new_tile;
	int		nomove;

	new_x = g->player_x;
	new_y = g->player_y;
	nomove = key_move(keycode, g, &new_x, &new_y);
	if (nomove == 1)
		return (0);
	if (is_move_valid(g, new_x, new_y))
	{
		new_tile = g->map[new_y][new_x];
		move_player(g, new_x, new_y);
		if (g->map[g->exit_y][g->exit_x] != 'P' && g->collectibles != 0)
			g->map[g->exit_y][g->exit_x] = 'E';
		draw_map(g);
		ft_printf("Moves: %d\n", g->moves);
		if (new_tile == 'E' && g->collectibles == 0)
			game_success(g);
	}
	return (0);
}
