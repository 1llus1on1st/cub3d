#include "cub3d.h"

/*
Shuts the game down cleanly.
1.	Frees textures, the frame image and the window
2.	Frees the scene memory
3.	Exits with status 0
*/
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

/*
Handles a key press event.
1.	Closes the game when ESC is pressed
2.	Marks the pressed key as held down
*/
int	key_press(int keycode, t_game *game)
{
	if (keycode == KEY_ESC)
		close_game(game);
	set_key_state(game, keycode, 1);
	return (0);
}

/*
Handles a key release event by marking the key as no longer held.
*/
int	key_release(int keycode, t_game *game)
{
	set_key_state(game, keycode, 0);
	return (0);
}

/*
Runs once per frame from the mlx loop.
1.	Rotates the player according to the held arrow keys
2.	Moves the player according to the held WASD keys
3.	Renders and displays the new frame
*/
int	game_loop(t_game *game)
{
	rotate_player(game);
	move_player(game);
	return (render_frame(game));
}

/*
Registers the mlx event handlers.
1.	Connects key press and key release events
2.	Connects the window close button
3.	Installs game_loop as the per-frame loop hook
*/
void	setup_hooks(t_game *game)
{
	mlx_hook(game->win, 2, 0, key_press, game);
	mlx_hook(game->win, 3, 0, key_release, game);
	mlx_hook(game->win, 17, 0, close_game, game);
	mlx_loop_hook(game->mlx, game_loop, game);
}
