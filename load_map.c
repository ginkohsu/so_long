/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   load_map.c                                         :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: jinxu <jinxu@student.hive.fi>              +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2025/08/10 23:52:53 by jinxu             #+#    #+#             */
/*   Updated: 2025/08/12 19:57:31 by jinxu            ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "so_long.h"

static int	count_lines(const char *file)
{
	int		fd;
	int		count;
	char	*line;	

	fd = open(file, O_RDONLY);
	if (fd < 0)
		return (-1);
	count = 0;
	line = get_next_line(fd);
	while (line)
	{
		count++;
		free(line);
		line = get_next_line(fd);
	}
	close(fd);
	return (count);
}

static char	*trim_newline(char *line)
{
	char	*trimmed;

	if (!line)
		return (NULL);
	if (line[0] != '\0' && line[ft_strlen(line) - 1] == '\n')
	{
		trimmed = ft_strtrim(line, "\n");
		free(line);
		return (trimmed);
	}
	return (line);
}

static int	read_map_lines(t_game *g, int fd)
{
	int	i;

	i = 0;
	while (i < g->map_height)
	{
		g->map[i] = get_next_line(fd);
		if (!g->map[i])
			return (1);
		g->map[i] = trim_newline(g->map[i]);
		if (!g->map[i])
			return (1);
		i++;
	}
	g->map[i] = NULL;
	return (0);
}

int	load_map(t_game *g, const char *file)
{
	int		fd;

	g->map_height = count_lines(file);
	if (g->map_height <= 0)
		return (1);
	g->map = malloc(sizeof(char *) * (g->map_height + 1));
	if (!g->map)
		return (1);
	fd = open(file, O_RDONLY);
	if (fd < 0)
		return (1);
	if (read_map_lines(g, fd))
		return (close(fd), 1);
	close (fd);
	if (g->map[0] == NULL || ft_strlen_z(g->map[0]) == 0)
		return (1);
	g->map_width = ft_strlen_z(g->map[0]);
	return (0);
}
