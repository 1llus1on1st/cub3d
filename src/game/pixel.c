#include "cub3d.h"

/*
Writes one pixel into the frame image.
1.	Ignores coordinates outside the window
2.	Computes the byte address from the line length and pixel size
3.	Stores the color at that address
*/
void	put_pixel(t_game *game, int x, int y, int color)
{
	char	*dst;

	if (x < 0 || x >= WIN_W || y < 0 || y >= WIN_H)
		return ;
	dst = game->addr + y * game->line_len + x * (game->bpp / 8);
	*(unsigned int *)dst = color;
}
