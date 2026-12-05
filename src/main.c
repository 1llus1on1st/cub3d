#include "cub3d.h"

/*
Checks that a path ends with the .cub extension.
1.	Rejects paths too short to hold a name plus extension
2.	Compares the last four characters with ".cub"
*/
static int	has_cub_extension(char *path)
{
	int	len;

	len = ft_strlen(path);
	if (len < 5)
		return (0);
	return (ft_strncmp(&path[len - 4], ".cub", 4) == 0);
}

/*
Reads, parses and validates the map file.
1.	Reads the whole file and splits it into lines
2.	Parses the texture and color headers
3.	Builds the map grid from the remaining lines
4.	Validates the map
5.	Frees the header lines, which are no longer needed
*/
static void	load_scene(t_game *game, char *path)
{
	char	*raw;
	char	**lines;
	int		map_start;
	int		i;

	raw = load_and_read(path);
	lines = split_lines(raw);
	free(raw);
	if (!lines)
		error_exit("could not split map file into lines", NULL);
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

/*
Program entry point.
1.	Checks the argument count and the .cub extension
2.	Loads and validates the scene
3.	Initializes the window, the player and the event hooks
4.	Starts the mlx event loop
*/
int	main(int argc, char **argv)
{
	t_game	game;

	if (argc != 2)
		error_exit("usage: ./cub3d <map.cub>", NULL);
	if (!has_cub_extension(argv[1]))
		error_exit("map file must have a .cub extension", NULL);
	ft_bzero(&game, sizeof(t_game));
	load_scene(&game, argv[1]);
	init_game(&game);
	init_player(&game);
	setup_hooks(&game);
	mlx_loop(game.mlx);
	return (0);
}
