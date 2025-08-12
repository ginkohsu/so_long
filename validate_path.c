/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   validate_path.c                                    :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: jinxu <jinxu@student.hive.fi>              +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2025/08/11 20:34:17 by jinxu             #+#    #+#             */
/*   Updated: 2025/08/12 21:44:39 by jinxu            ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "so_long.h"

static void	flood_fill(t_game *g, char **map, int y, int x)
{
	if (y < 0 || y >= g->map_height || x < 0 || x >= g->map_width)
		return ;
	if (map[y][x] == '1' || map[y][x] == 'V')
		return ;
	map[y][x] = 'V';
	flood_fill(g, map, y + 1, x);
	flood_fill(g, map, y - 1, x);
	flood_fill(g, map, y, x + 1);
	flood_fill(g, map, y, x - 1);
}

static char	**copy_map(t_game *g)
{
	int		i;
	char	**copy;

	copy = malloc(sizeof(char *) * (g->map_height + 1));
	if (!copy)
		return (NULL);
	i = 0;
	while (i < g->map_height)
	{
		copy[i] = ft_strdup(g->map[i]);
		if (!copy[i])
		{
			free_double_pointer(copy);
			return (NULL);
		}
		i++;
	}
	copy[i] = NULL;
	return (copy);
}

static void	find_player(t_game *g, int *py, int *px)
{
	int		y;
	int		x;
	char	c;

	y = 0;
	while (y < g->map_height)
	{
		x = 0;
		while (x < g->map_width)
		{
			c = g->map[y][x];
			if (c == 'P')
			{
				*py = y;
				*px = x;
			}
			x++;
		}
		y++;
	}
}

int	check_path(t_game *g)
{
	int		py;
	int		px;
	char	**tmp;
	int		x;
	int		y;

	tmp = copy_map(g);
	if (!tmp)
		return (1);
	find_player(g, &py, &px);
	flood_fill(g, tmp, py, px);
	y = 0;
	while (y < g->map_height)
	{
		x = 0;
		while (x < g->map_width)
		{
			if (g->map[y][x] == 'C' || g->map[y][x] == 'E')
				if (tmp[y][x] != 'V')
					return (free_double_pointer(tmp), 1);
			x++;
		}
		y++;
	}
	return (free_double_pointer(tmp), 0);
}
