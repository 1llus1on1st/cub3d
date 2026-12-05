#include "cub3d.h"

/*
Runs every map check.
1.	Checks that all characters are valid
2.	Checks that there is exactly one player
3.	Checks that the map is closed by walls
*/
void	validate_map(t_scene *scene)
{
	validate_map_chars(scene);
	validate_player(scene);
	validate_closed(scene);
}
