#include "cub3d.h"

/*
Finds the index of the last non-blank map line.
1.	Scans from map_start to the end of the lines
2.	Exits with an error when the map is empty
*/
static int	last_map_line(char **lines, int map_start, t_scene *scene)
{
	int	last;
	int	i;

	last = -1;
	i = map_start;
	while (lines[i])
	{
		if (!is_blank_line(lines[i]))
			last = i;
		i++;
	}
	if (last < 0)
		error_exit("map is empty", scene);
	return (last);
}

/*
Prepares the map lines for the grid.
1.	Finds the last map line
2.	Exits with an error when a blank line appears inside the map
3.	Frees any trailing lines after the map and ends the array there
4.	Returns the number of map rows
*/
static int	trim_map(char **lines, int map_start, t_scene *scene)
{
	int	last;
	int	i;

	last = last_map_line(lines, map_start, scene);
	i = map_start;
	while (i < last)
	{
		if (is_blank_line(lines[i]))
			error_exit("blank line inside map", scene);
		i++;
	}
	i = last + 1;
	while (lines[i])
		free(lines[i++]);
	lines[last + 1] = NULL;
	return (last - map_start + 1);
}

/*
Builds the map structure from the raw lines.
1.	Trims the lines and counts the rows
2.	Allocates the grid and the row length array
3.	Points each grid row at its line and records its length
4.	Tracks the widest row and stores the height
5.	Records map_start so cleanup knows which lines the grid owns
*/
void	build_map(char **lines, int map_start, t_scene *scene)
{
	int	count;
	int	i;

	count = trim_map(lines, map_start, scene);
	scene->map.grid = ft_calloc(count + 1, sizeof(char *));
	if (!scene->map.grid)
		error_exit("allocation failed", scene);
	scene->map.row_len = malloc(sizeof(int) * count);
	if (!scene->map.row_len)
		error_exit("allocation failed", scene);
	scene->map.width = 0;
	i = 0;
	while (i < count)
	{
		scene->map.grid[i] = lines[map_start + i];
		scene->map.row_len[i] = ft_strlen(scene->map.grid[i]);
		if (scene->map.row_len[i] > scene->map.width)
			scene->map.width = scene->map.row_len[i];
		i++;
	}
	scene->map.height = count;
	scene->map_start = map_start;
}
