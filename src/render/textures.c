#include "cub3d.h"

/*
Returns the scene path of the texture with the given index.
*/
static char	*texture_path(t_scene *scene, int i)
{
	if (i == TEX_NO)
		return (scene->path_no);
	if (i == TEX_SO)
		return (scene->path_so);
	if (i == TEX_WE)
		return (scene->path_we);
	return (scene->path_ea);
}

/*
Loads one XPM texture.
1.	Loads the image file and records its size
2.	Fetches its data address and pixel format
3.	Returns 0 on failure
*/
static int	load_one(t_game *game, t_texture *tex, char *path)
{
	tex->img = mlx_xpm_file_to_image(game->mlx, path,
			&tex->width, &tex->height);
	if (!tex->img)
		return (0);
	tex->addr = mlx_get_data_addr(tex->img, &tex->bpp,
			&tex->line_len, &tex->endian);
	return (tex->addr != NULL);
}

/*
Destroys every loaded texture image.
*/
void	free_textures(t_game *game)
{
	int	i;

	i = 0;
	while (i < TEX_COUNT)
	{
		if (game->tex[i].img)
			mlx_destroy_image(game->mlx, game->tex[i].img);
		game->tex[i].img = NULL;
		i++;
	}
}

/*
Loads the four wall textures.
Returns 0 as soon as one of them fails to load.
*/
int	load_textures(t_game *game)
{
	int	i;

	i = 0;
	while (i < TEX_COUNT)
	{
		if (!load_one(game, &game->tex[i], texture_path(&game->scene, i)))
			return (0);
		i++;
	}
	return (1);
}
