#ifndef RENDER_H
# define RENDER_H

# include "types.h"

void	cast_ray(t_game *game, int x, t_ray *ray);
void	init_ray(t_game *game, int x, t_ray *ray);
int		pack_color(t_color color);
int		render_frame(t_game *game);
void	draw_column(t_game *game, int x, t_ray *ray);
int		load_textures(t_game *game);
void	free_textures(t_game *game);

#endif