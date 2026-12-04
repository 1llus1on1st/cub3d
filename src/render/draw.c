#include "cub3d.h"

int	pack_color(t_color color)
{
	return ((color.r << 16) | (color.g << 8) | color.b);
}

static int	get_tex_x(t_game *game, t_ray *ray, t_texture *tex)
{
	double	wall_x;
	int		tex_x;

	if (ray->side == 0)
		wall_x = game->player.pos_y + ray->dist * ray->dir_y;
	else
		wall_x = game->player.pos_x + ray->dist * ray->dir_x;
	wall_x -= floor(wall_x);
	tex_x = (int)(wall_x * tex->width);
	if (tex_x >= tex->width)
		tex_x = tex->width - 1;
	if ((ray->side == 0 && ray->dir_x < 0)
		|| (ray->side == 1 && ray->dir_y > 0))
		tex_x = tex->width - tex_x - 1;
	return (tex_x);
}

static int	tex_pixel(t_texture *tex, int x, int y)
{
	char	*src;

	src = tex->addr + y * tex->line_len + x * (tex->bpp / 8);
	return (*(unsigned int *)src & 0xFFFFFF);
}

static int	draw_wall(t_game *game, int x, t_ray *ray, int y)
{
	t_texture	*tex;
	double		step;
	double		tex_pos;
	int			tex_x;
	int			tex_y;

	tex = &game->tex[ray->tex];
	tex_x = get_tex_x(game, ray, tex);
	step = (double)tex->height / ray->line_height;
	tex_pos = (ray->draw_start - WIN_H / 2 + ray->line_height / 2) * step;
	while (y <= ray->draw_end)
	{
		tex_y = (int)tex_pos;
		if (tex_y >= tex->height)
			tex_y = tex->height - 1;
		put_pixel(game, x, y, tex_pixel(tex, tex_x, tex_y));
		tex_pos += step;
		y++;
	}
	return (y);
}

void	draw_column(t_game *game, int x, t_ray *ray)
{
	int	y;
	int	sky;
	int	ground;

	sky = pack_color(game->scene.ceiling_color);
	ground = pack_color(game->scene.floor_color);
	y = 0;
	while (y < ray->draw_start)
	{
		put_pixel(game, x, y, sky);
		y++;
	}
	y = draw_wall(game, x, ray, y);
	while (y < WIN_H)
	{
		put_pixel(game, x, y, ground);
		y++;
	}
}
