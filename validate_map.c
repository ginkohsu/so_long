/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   validate_map.c                                     :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: jinxu <jinxu@student.hive.fi>              +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2025/08/11 01:07:17 by jinxu             #+#    #+#             */
/*   Updated: 2025/08/12 21:39:43 by jinxu            ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "so_long.h"

static int	is_rectangular(t_game *g)
{
	int	i;
	int	len;

	i = 0;
	while (i < g->map_height)
	{
		len = (int)ft_strlen(g->map[i]);
		if (len != g->map_width)
			return (0);
		i++;
	}
	return (1);
}

static int	enclose_walls_check(t_game *g)
{
	int		i;
	char	c;
	char	c_;

	i = 0;
	while (i < g->map_height)
	{
		c = g->map[i][0];
		c_ = g->map[i][g->map_width - 1];
		if (c != '1' || c_ != '1')
			return (0);
		i++;
	}
	i = 0;
	while (i < g->map_width)
	{
		c = g->map[0][i];
		c_ = g->map[g->map_height - 1][i];
		if (c != '1' || c_ != '1')
			return (0);
		i++;
	}
	return (1);
}

int	count_elements(char c, int *nu_p, int *nu_e, int *nu_c)
{
	if (c == 'P')
		(*nu_p)++;
	else if (c == 'E')
		(*nu_e)++;
	else if (c == 'C')
		(*nu_c)++;
	else if (c != '0' && c != '1')
		return (1);
	return (0);
}

static int	chars_check(t_game *g, int *player, int *exit_, int *collect)
{
	int	x;
	int	y;

	*player = 0;
	*exit_ = 0;
	*collect = 0;
	y = 0;
	while (y < g->map_height)
	{
		x = 0;
		while (x < g->map_width)
		{
			if (count_elements(g->map[y][x], player, exit_, collect))
				return (0);
			x++;
		}
		y++;
	}
	if ((*player) != 1 || (*exit_) != 1 || (*collect) < 1)
		return (0);
	return (1);
}

int	validate_map(t_game *g)
{
	int	player;
	int	exit_;
	int	collect;

	if (!is_rectangular(g))
		return (1);
	if (!enclose_walls_check(g))
		return (1);
	if (!chars_check(g, &player, &exit_, &collect))
		return (1);
	g->collectibles = collect;
	return (0);
}
