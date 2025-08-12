/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   render.c                                           :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: jinxu <jinxu@student.hive.fi>              +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2025/08/11 21:44:55 by jinxu             #+#    #+#             */
/*   Updated: 2025/08/12 23:27:51 by jinxu            ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */
#include "so_long.h"

static void	*load_one(void *mlx, char *path)
{
	void	*img;
	int		w;
	int		h;	

	img = mlx_xpm_file_to_image(mlx, path, &w, &h);
	if (!img)
		return (NULL);
	return (img);
}

int	load_images(t_game *g)
{
	g->img_wall = load_one(g->mlx, IMG_WALL);
	g->img_floor = load_one(g->mlx, IMG_FLOOR);
	g->img_player = load_one(g->mlx, IMG_PLAYER);
	g->img_collectible = load_one(g->mlx, IMG_COLL);
	g->img_exit = load_one(g->mlx, IMG_EXIT);
	if (!g->img_wall || !g->img_floor || !g->img_player
		|| !g->img_collectible || !g->img_exit)
		return (1);
	return (0);
}

void	*put_img(t_game *g, char tile)
{
	if (tile == '1')
		return (g->img_wall);
	else if (tile == 'C')
		return (g->img_collectible);
	else if (tile == 'E')
		return (g->img_exit);
	else if (tile == 'P')
		return (g->img_player);
	return (NULL);
}

void	draw_map(t_game *g)
{
	int		x;
	int		y;
	char	tile;
	void	*img;

	y = 0;
	while (y < g->map_height)
	{
		x = 0;
		while (x < g->map_width)
		{
			tile = g->map[y][x];
			mlx_put_image_to_window(g->mlx, g->win, g->img_floor,
				x * TILE_SIZE, y * TILE_SIZE);
			img = put_img(g, tile);
			if (img)
				mlx_put_image_to_window(g->mlx, g->win, img,
					x * TILE_SIZE, y * TILE_SIZE);
			x++;
		}
		y++;
	}
}
