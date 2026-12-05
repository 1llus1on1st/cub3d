#include "cub3d.h"

/*
Records whether a movement or rotation key is held.
1.	Matches the keycode with W, A, S, D, LEFT or RIGHT
2.	Stores the given state (1 pressed, 0 released) in game->keys
3.	Ignores any other key
*/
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

/*
Moves the player from the held WASD keys.
1.	Computes forward and sideways input from the key states
2.	Normalizes the direction so diagonal movement is not faster
3.	Rotates the input into world space using the view direction
4.	Applies the move through try_move for collision
*/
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

/*
Rotates a 2D vector in place by an angle given as cosine and sine.
*/
static void	rotate_vec(double *x, double *y, double c, double s)
{
	double	old_x;

	old_x = *x;
	*x = old_x * c - *y * s;
	*y = old_x * s + *y * c;
}

/*
Turns the player with the LEFT and RIGHT keys.
1.	Computes the rotation angle from the held keys
2.	Rotates both the direction vector and the camera plane
3.	Does nothing when no rotation key is held
*/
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
