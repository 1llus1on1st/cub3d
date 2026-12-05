#include "cub3d.h"

/*
Checks whether a point lies inside a wall.
1.	Converts the world position to map cell coordinates
2.	Returns true when that cell is a wall or outside the map
*/
static int	blocked(t_scene *scene, double x, double y)
{
	return (is_wall(scene, (int)floor(x), (int)floor(y)));
}

/*
Checks whether the player can occupy a position.
1.	Tests the four corners of a square hitbox around the point
2.	Returns true only when none of the corners is blocked
*/
static int	can_stand(t_scene *scene, double x, double y)
{
	return (!blocked(scene, x - HITBOX, y - HITBOX)
		&& !blocked(scene, x + HITBOX, y - HITBOX)
		&& !blocked(scene, x - HITBOX, y + HITBOX)
		&& !blocked(scene, x + HITBOX, y + HITBOX));
}

/*
Moves the player by dx and dy with wall collision.
1.	Applies the x movement only when the new position is free
2.	Applies the y movement separately so the player slides along walls
*/
void	try_move(t_game *game, double dx, double dy)
{
	t_player	*p;

	p = &game->player;
	if (can_stand(&game->scene, p->pos_x + dx, p->pos_y))
		p->pos_x += dx;
	if (can_stand(&game->scene, p->pos_x, p->pos_y + dy))
		p->pos_y += dy;
}
