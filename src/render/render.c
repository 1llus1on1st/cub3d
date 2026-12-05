#include "cub3d.h"

/*
Draws the whole scene into the frame image.
Casts one ray and draws one column for every screen x position.
*/
static void	draw_scene(t_game *game)
{
	t_ray	ray;
	int		x;

	x = 0;
	while (x < WIN_W)
	{
		cast_ray(game, x, &ray);
		draw_column(game, x, &ray);
		x++;
	}
}

/*
Renders one frame.
1.	Draws the scene into the image
2.	Displays the image in the window
*/
int	render_frame(t_game *game)
{
	draw_scene(game);
	mlx_put_image_to_window(game->mlx, game->win, game->img, 0, 0);
	return (0);
}
