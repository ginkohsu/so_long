/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   so_long.h                                          :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: jinxu <jinxu@student.hive.fi>              +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2025/08/10 20:07:36 by jinxu             #+#    #+#             */
/*   Updated: 2025/08/12 23:56:03 by jinxu            ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */
#ifndef SO_LONG_H
# define SO_LONG_H

# include "libft/libft.h" 
# include "mlx.h"
# include <fcntl.h>

# define KEY_W		119
# define KEY_A		97
# define KEY_S		115
# define KEY_D		100
# define KEY_ESC	65307

enum e_event
{
	PRESS = 2,
	DESTROY = 17
};

enum e_mask
{
	PRESS_MASK = 1L << 0,
	DESTROY_MASK = 1L << 17
};

# define TILE_SIZE 64
# define IMG_WALL       "textures/wall.xpm"
# define IMG_FLOOR      "textures/floor.xpm"
# define IMG_PLAYER     "textures/player.xpm"
# define IMG_COLL       "textures/collectible.xpm"
# define IMG_EXIT       "textures/exit.xpm"

typedef struct s_game
{
	void	*mlx;
	void	*win;
	char	**map;
	int		map_width;
	int		map_height;
	int		player_x;
	int		player_y;
	int		exit_x;
	int		exit_y;
	int		collectibles;
	int		moves;
	void	*img_wall;
	void	*img_floor;
	void	*img_player;
	void	*img_exit;
	void	*img_collectible;
}	t_game;

int		load_map(t_game *g, const char *file);
int		load_images(t_game *g);
int		validate_map(t_game *g);
int		check_path(t_game *g);
void	draw_map(t_game *g);
int		handle_key(int keycode, t_game *g);
void	free_double_pointer(char **arr);
int		ft_exit(t_game *game);
void	handle_error(t_game *game, char *msg, int free_map);

#endif
