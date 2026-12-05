#include "cub3d.h"

/*
Returns the distance a ray travels between two grid lines along one axis.
Uses a very large value when the direction component is zero.
*/
static double	delta_dist(double dir)
{
	if (dir == 0)
		return (1e30);
	return (fabs(1.0 / dir));
}

/*
Initializes the x stepping of a ray.
1.	Chooses the step direction from the sign of the ray direction
2.	Computes the distance to the first vertical grid line
*/
static void	init_step_x(t_player *p, t_ray *ray)
{
	if (ray->dir_x < 0)
	{
		ray->step_x = -1;
		ray->side_x = (p->pos_x - ray->map_x) * ray->delta_x;
	}
	else
	{
		ray->step_x = 1;
		ray->side_x = (ray->map_x + 1.0 - p->pos_x) * ray->delta_x;
	}
}

/*
Initializes the y stepping of a ray.
1.	Chooses the step direction from the sign of the ray direction
2.	Computes the distance to the first horizontal grid line
*/
static void	init_step_y(t_player *p, t_ray *ray)
{
	if (ray->dir_y < 0)
	{
		ray->step_y = -1;
		ray->side_y = (p->pos_y - ray->map_y) * ray->delta_y;
	}
	else
	{
		ray->step_y = 1;
		ray->side_y = (ray->map_y + 1.0 - p->pos_y) * ray->delta_y;
	}
}

/*
Prepares the ray for one screen column.
1.	Computes the ray direction from the camera plane position
2.	Starts from the player's map cell
3.	Computes the delta distances and the initial step values
*/
void	init_ray(t_game *game, int x, t_ray *ray)
{
	double	camera_x;

	camera_x = 2.0 * x / WIN_W - 1.0;
	ray->dir_x = game->player.dir_x + game->player.plane_x * camera_x;
	ray->dir_y = game->player.dir_y + game->player.plane_y * camera_x;
	ray->map_x = (int)game->player.pos_x;
	ray->map_y = (int)game->player.pos_y;
	ray->delta_x = delta_dist(ray->dir_x);
	ray->delta_y = delta_dist(ray->dir_y);
	init_step_x(&game->player, ray);
	init_step_y(&game->player, ray);
}
