#include "cub3d.h"

int	pack_color(t_color color)
{
	return ((color.r << 16) | (color.g << 8) | color.b);
}

static int	wall_color(t_ray *ray)
{
	if (ray->side == 0)
		return (WALL_COLOR_X);
	return (WALL_COLOR_Y);
}

void	draw_column(t_game *game, int x, t_ray *ray)
{
	int	y;
	int	sky;
	int	ground;
	int	wall;

	sky = pack_color(game->scene.ceiling_color);
	ground = pack_color(game->scene.floor_color);
	wall = wall_color(ray);
	y = 0;
	while (y < ray->draw_start)
	{
		put_pixel(game, x, y, sky);
		y++;
	}
	while (y <= ray->draw_end)
	{
		put_pixel(game, x, y, wall);
		y++;
	}
	while (y < WIN_H)
	{
		put_pixel(game, x, y, ground);
		y++;
	}
}
