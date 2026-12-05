#include "cub3d.h"

static void	load_scene(t_game *game, char *path)
{
	char	*raw;
	char	**lines;
	int		map_start;
	int		i;

	raw = load_and_read(path);
	lines = split_lines(raw);
	free(raw);
	game->scene.map_start = -1;
	game->scene.raw_lines = lines;
	map_start = parse_headers(lines, &game->scene);
	build_map(lines, map_start, &game->scene);
	validate_map(&game->scene);
	i = 0;
	while (i < map_start)
		free(lines[i++]);
	free(lines);
	game->scene.raw_lines = NULL;
}

static void	fake_textures(t_game *game)
{
	int			i;
	int			x;
	int			y;
	t_texture	*t;

	i = -1;
	while (++i < TEX_COUNT)
	{
		t = &game->tex[i];
		t->width = 128;
		t->height = 128;
		t->bpp = 32;
		t->line_len = 128 * 4;
		t->addr = malloc(128 * t->line_len);
		y = -1;
		while (++y < 128)
		{
			x = -1;
			while (++x < 128)
				*(unsigned int *)(t->addr + y * t->line_len + x * 4)
					= x | (y << 8);
		}
	}
}

static unsigned int	px(t_game *game, int x, int y)
{
	return (*(unsigned int *)(game->addr + y * game->line_len + x * 4));
}

static int	count_u_errors(t_game *game)
{
	int				x;
	int				bad;
	unsigned int	prev;
	unsigned int	v;

	bad = 0;
	prev = 0;
	x = 0;
	while (x < WIN_W)
	{
		v = px(game, x, WIN_H / 2) & 0xFF;
		if (v < prev && prev - v < 64)
			bad++;
		prev = v;
		x++;
	}
	return (bad);
}

static int	count_v_errors(t_game *game, t_ray *r)
{
	int				y;
	int				bad;
	unsigned int	prev;
	unsigned int	v;

	bad = 0;
	prev = 0;
	y = r->draw_start;
	while (y <= r->draw_end)
	{
		v = (px(game, WIN_W / 2, y) >> 8) & 0xFF;
		if (v < prev)
			bad++;
		prev = v;
		y++;
	}
	if (r->line_height <= WIN_H
		&& ((px(game, WIN_W / 2, r->draw_start) >> 8) & 0xFF) > 1)
		bad++;
	if (r->line_height <= WIN_H
		&& ((px(game, WIN_W / 2, r->draw_end) >> 8) & 0xFF) < 126)
		bad++;
	return (bad);
}

int	main(int argc, char **argv)
{
	t_game	game;
	t_ray	r;
	int		x;
	int		bad;

	if (argc != 2)
		return (2);
	ft_bzero(&game, sizeof(t_game));
	load_scene(&game, argv[1]);
	init_player(&game);
	game.bpp = 32;
	game.line_len = WIN_W * 4;
	game.addr = malloc(WIN_H * game.line_len);
	fake_textures(&game);
	x = -1;
	while (++x < WIN_W)
	{
		cast_ray(&game, x, &r);
		draw_column(&game, x, &r);
	}
	cast_ray(&game, WIN_W / 2, &r);
	bad = count_u_errors(&game) + count_v_errors(&game, &r);
	printf("%s: centre face tex=%d, %d errors\n", argv[1], r.tex, bad);
	return (bad != 0);
}
