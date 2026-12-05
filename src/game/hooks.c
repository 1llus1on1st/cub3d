#include "cub3d.h"

int	close_game(t_game *game)
{
	free_textures(game);
	if (game->img)
		mlx_destroy_image(game->mlx, game->img);
	if (game->win)
		mlx_destroy_window(game->mlx, game->win);
	free_scene(&game->scene);
	exit(0);
	return (0);
}
int	key_press(int keycode, t_game *game)
{
	if (keycode == KEY_ESC)
		close_game(game);
	set_key_state(game, keycode, 1);
	return (0);
}

int	key_release(int keycode, t_game *game)
{
	set_key_state(game, keycode, 0);
	return (0);
}

int	game_loop(t_game *game)
{
	rotate_player(game);
	move_player(game);
	return (render_frame(game));
}

void	setup_hooks(t_game *game)
{
	mlx_hook(game->win, 2, 0, key_press, game);
	mlx_hook(game->win, 3, 0, key_release, game);
	mlx_hook(game->win, 17, 0, close_game, game);
	mlx_loop_hook(game->mlx, game_loop, game);
}
