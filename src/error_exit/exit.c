#include "cub3d.h"

/*
Frees the parsed map.
1.	Returns early when no grid was allocated
2.	Frees every row string, then the grid array
3.	Frees the array holding each row length
*/
static void	free_map(t_map *map)
{
	int	i;

	if (!map->grid)
		return ;
	i = 0;
	while (map->grid[i])
		free(map->grid[i++]);
	free(map->grid);
	free(map->row_len);
}

/*
Frees the raw lines read from the map file.
1.	Returns early when raw_lines is NULL
2.	Frees only the lines before map_start, because later lines are
	owned by the map grid
3.	Frees all lines up to the NULL terminator when map_start is not set
4.	Frees the array itself
*/
static void	free_raw_lines(t_scene *scene)
{
	int	i;
	int	end;

	if (!scene->raw_lines)
		return ;
	end = scene->map_start;
	if (end < 0)
	{
		end = 0;
		while (scene->raw_lines[end])
			end++;
	}
	i = 0;
	while (i < end)
		free(scene->raw_lines[i++]);
	free(scene->raw_lines);
}

/*
Releases every allocation owned by a scene.
1.	Frees leftover raw lines
2.	Frees the four texture paths
3.	Frees the map grid and row lengths
*/
void	free_scene(t_scene *scene)
{
	free_raw_lines(scene);
	free(scene->path_no);
	free(scene->path_so);
	free(scene->path_we);
	free(scene->path_ea);
	free_map(&scene->map);
}

/*
Reports a fatal error and terminates the program.
1.	Frees the scene when one is given
2.	Prints "Error" followed by the message on stderr
3.	Exits with status 1
*/
void	error_exit(char *msg, t_scene *scene)
{
	if (scene)
		free_scene(scene);
	ft_putstr_fd("Error\n", 2);
	ft_putstr_fd(msg, 2);
	ft_putstr_fd("\n", 2);
	exit(1);
}
