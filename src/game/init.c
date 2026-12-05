#include "cub3d.h"

/*
Aborts the game when mlx initialization fails.
1.	Releases textures, the image and the window created so far
2.	Prints the error and frees the scene through error_exit
*/
static void	init_fail(t_game *game, char *msg)
{
	free_textures(game);
	if (game->img)
		mlx_destroy_image(game->mlx, game->img);
	if (game->win)
		mlx_destroy_window(game->mlx, game->win);
	error_exit(msg, &game->scene);
}

/*
Initializes the mlx connection and rendering resources.
1.	Opens the mlx connection and the window
2.	Creates the image buffer used to draw each frame
3.	Fetches the image data address and pixel format
4.	Loads the wall textures
5.	Calls init_fail on any failure
*/
void	init_game(t_game *game)
{
	game->mlx = mlx_init();
	if (!game->mlx)
		init_fail(game, "mlx_init failed");
	game->win = mlx_new_window(game->mlx, WIN_W, WIN_H, "cub3D");
	if (!game->win)
		init_fail(game, "mlx_new_window failed");
	game->img = mlx_new_image(game->mlx, WIN_W, WIN_H);
	if (!game->img)
		init_fail(game, "mlx_new_image failed");
	game->addr = mlx_get_data_addr(game->img, &game->bpp,
			&game->line_len, &game->endian);
	if (!game->addr)
		init_fail(game, "mlx_get_data_addr failed");
	if (!load_textures(game))
		init_fail(game, "could not load texture");
}
