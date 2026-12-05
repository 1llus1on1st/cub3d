#include "cub3d.h"

/*
Checks whether a map cell blocks movement and rays.
Cells outside the map, walls and spaces count as walls.
*/
int	is_wall(t_scene *scene, int x, int y)
{
	if (y < 0 || y >= scene->map.height)
		return (1);
	if (x < 0 || x >= scene->map.row_len[y])
		return (1);
	return (scene->map.grid[y][x] == '1' || scene->map.grid[y][x] == ' ');
}

/*
Advances a ray cell by cell until it hits a wall (DDA algorithm).
1.	Moves along x or y, whichever grid line is closer
2.	Records which side was crossed
3.	Stops when the new cell is a wall
*/
static void	run_dda(t_scene *scene, t_ray *ray)
{
	while (1)
	{
		if (ray->side_x < ray->side_y)
		{
			ray->side_x += ray->delta_x;
			ray->map_x += ray->step_x;
			ray->side = 0;
		}
		else
		{
			ray->side_y += ray->delta_y;
			ray->map_y += ray->step_y;
			ray->side = 1;
		}
		if (is_wall(scene, ray->map_x, ray->map_y))
			return ;
	}
}

/*
Computes the vertical extent of the wall slice on screen.
1.	Clamps the distance to MIN_DIST to avoid huge heights
2.	Derives the line height and centers it in the window
3.	Clamps the start and end to the screen
*/
static void	set_draw_range(t_ray *ray)
{
	double	dist;

	dist = ray->dist;
	if (dist < MIN_DIST)
		dist = MIN_DIST;
	ray->line_height = (int)(WIN_H / dist);
	ray->draw_start = WIN_H / 2 - ray->line_height / 2;
	ray->draw_end = WIN_H / 2 + ray->line_height / 2;
	if (ray->draw_start < 0)
		ray->draw_start = 0;
	if (ray->draw_end >= WIN_H)
		ray->draw_end = WIN_H - 1;
}

/*
Chooses the wall texture from the side that was hit and the ray direction.
*/
static int	pick_texture(t_ray *ray)
{
	if (ray->side == 0)
	{
		if (ray->dir_x > 0)
			return (TEX_WE);
		return (TEX_EA);
	}
	if (ray->dir_y > 0)
		return (TEX_NO);
	return (TEX_SO);
}

/*
Casts the ray for one screen column.
1.	Initializes the ray and runs the DDA until a wall is hit
2.	Picks the texture
3.	Computes the perpendicular distance, which avoids fisheye distortion
4.	Computes the draw range
*/
void	cast_ray(t_game *game, int x, t_ray *ray)
{
	init_ray(game, x, ray);
	run_dda(&game->scene, ray);
	ray->tex = pick_texture(ray);
	if (ray->side == 0)
		ray->dist = ray->side_x - ray->delta_x;
	else
		ray->dist = ray->side_y - ray->delta_y;
	set_draw_range(ray);
}
