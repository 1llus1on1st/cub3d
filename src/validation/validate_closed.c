#include "cub3d.h"

/*
Returns the map character at (y, x), or a space when outside the map.
*/
static char	cell_at(t_scene *scene, int y, int x)
{
	if (y < 0 || y >= scene->map.height)
		return (' ');
	if (x < 0 || x >= scene->map.row_len[y])
		return (' ');
	return (scene->map.grid[y][x]);
}

/*
Checks whether a cell is walkable, meaning not a wall and not a space.
*/
static int	is_open_cell(char c)
{
	return (c != '1' && c != ' ');
}

/*
Checks whether a cell touches a space or the outside of the map in any of its four directions.
*/
static int	is_leaky(t_scene *scene, int y, int x)
{
	return (cell_at(scene, y - 1, x) == ' '
		|| cell_at(scene, y + 1, x) == ' '
		|| cell_at(scene, y, x - 1) == ' '
		|| cell_at(scene, y, x + 1) == ' ');
}

/*
Checks one row of the map.
Exits with an error when a walkable cell is next to a space or the map edge.
*/
static void	check_row(t_scene *scene, int y)
{
	int	x;

	x = 0;
	while (x < scene->map.row_len[y])
	{
		if (is_open_cell(scene->map.grid[y][x]) && is_leaky(scene, y, x))
			error_exit("map is not closed", scene);
		x++;
	}
}

/*
Checks that the map is surrounded by walls by checking every row.
*/
void	validate_closed(t_scene *scene)
{
	int	y;

	y = 0;
	while (y < scene->map.height)
	{
		check_row(scene, y);
		y++;
	}
}
