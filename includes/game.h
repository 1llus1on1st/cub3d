#ifndef GAME_H
# define GAME_H

# include "types.h"

# define WIN_W 1024
# define WIN_H 768
# define KEY_ESC 53
# define FOV_PLANE 0.66
# define MIN_DIST 0.001
# define KEY_W 13
# define KEY_A 0
# define KEY_S 1
# define KEY_D 2
# define MOVE_SPEED 0.05
# define HITBOX 0.2
# define KEY_LEFT 123
# define KEY_RIGHT 124
# define ROT_SPEED 0.04


void	init_game(t_game *game);
void	put_pixel(t_game *game, int x, int y, int color);
int		close_game(t_game *game);
int		key_press(int keycode, t_game *game);
void	setup_hooks(t_game *game);
void	init_player(t_game *game);
int		is_wall(t_scene *scene, int x, int y);
void	set_key_state(t_game *game, int keycode, int state);
void	move_player(t_game *game);
int		key_release(int keycode, t_game *game);
int		game_loop(t_game *game);
void	rotate_player(t_game *game);
void	try_move(t_game *game, double dx, double dy);

#endif