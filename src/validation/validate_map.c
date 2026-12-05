#include "cub3d.h"

/*
Checks whether a character is allowed in the map.
*/
static int	is_map_char(char c)
{
	return (c == '0' || c == '1' || c == ' '
		|| c == 'N' || c == 'S' || c == 'E' || c == 'W');
}

/*
Checks every map character.
Exits with an error when an invalid character is found.
*/
void	validate_map_chars(t_scene *scene)
{
	int	y;
	int	x;

	y = 0;
	while (y < scene->map.height)
	{
		x = 0;
		while (x < scene->map.row_len[y])
		{
			if (!is_map_char(scene->map.grid[y][x]))
				error_exit("invalid character in map", scene);
			x++;
		}
		y++;
	}
}

/*
Checks whether a character is a player start (N, S, E or W).
*/
static int	is_player_char(char c)
{
	return (c == 'N' || c == 'S' || c == 'E' || c == 'W');
}

/*
Looks for player starts in one row.
1.	Records the position and direction of each player found
2.	Returns the updated player count
*/
static int	scan_row(t_scene *scene, int y, int count)
{
	int	x;

	x = 0;
	while (x < scene->map.row_len[y])
	{
		if (is_player_char(scene->map.grid[y][x]))
		{
			scene->player_x = x;
			scene->player_y = y;
			scene->player_dir = scene->map.grid[y][x];
			count++;
		}
		x++;
	}
	return (count);
}

/*
Checks that the map has exactly one player start.
Exits with an error when there are none or several.
*/
void	validate_player(t_scene *scene)
{
	int	y;
	int	count;

	count = 0;
	y = 0;
	while (y < scene->map.height)
	{
		count = scan_row(scene, y, count);
		y++;
	}
	if (count != 1)
		error_exit("map must contain exactly one player start", scene);
}
