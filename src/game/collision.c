#include "cub3d.h"

static int	blocked(t_scene *scene, double x, double y)
{
	return (is_wall(scene, (int)floor(x), (int)floor(y)));
}

static int	can_stand(t_scene *scene, double x, double y)
{
	return (!blocked(scene, x - HITBOX, y - HITBOX)
		&& !blocked(scene, x + HITBOX, y - HITBOX)
		&& !blocked(scene, x - HITBOX, y + HITBOX)
		&& !blocked(scene, x + HITBOX, y + HITBOX));
}

void	try_move(t_game *game, double dx, double dy)
{
	t_player	*p;

	p = &game->player;
	if (can_stand(&game->scene, p->pos_x + dx, p->pos_y))
		p->pos_x += dx;
	if (can_stand(&game->scene, p->pos_x, p->pos_y + dy))
		p->pos_y += dy;
}