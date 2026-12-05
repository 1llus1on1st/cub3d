#include "cub3d.h"

void	set_key_state(t_game *game, int keycode, int state)
{
	if (keycode == KEY_W)
		game->keys.w = state;
	else if (keycode == KEY_S)
		game->keys.s = state;
	else if (keycode == KEY_A)
		game->keys.a = state;
	else if (keycode == KEY_D)
		game->keys.d = state;
		else if (keycode == KEY_LEFT)
		game->keys.left = state;
	else if (keycode == KEY_RIGHT)
		game->keys.right = state;
}

void	move_player(t_game *game)
{
	t_player	*p;
	int			fwd;
	int			side;
	double		len;

	p = &game->player;
	fwd = game->keys.w - game->keys.s;
	side = game->keys.d - game->keys.a;
	if (fwd == 0 && side == 0)
		return ;
	len = sqrt(fwd * fwd + side * side);
	try_move(game,
		(p->dir_x * fwd - p->dir_y * side) / len * MOVE_SPEED,
		(p->dir_y * fwd + p->dir_x * side) / len * MOVE_SPEED);
}
static void	rotate_vec(double *x, double *y, double c, double s)
{
	double	old_x;

	old_x = *x;
	*x = old_x * c - *y * s;
	*y = old_x * s + *y * c;
}

void	rotate_player(t_game *game)
{
	t_player	*p;
	double		angle;

	p = &game->player;
	angle = (game->keys.right - game->keys.left) * ROT_SPEED;
	if (angle == 0)
		return ;
	rotate_vec(&p->dir_x, &p->dir_y, cos(angle), sin(angle));
	rotate_vec(&p->plane_x, &p->plane_y, cos(angle), sin(angle));
}