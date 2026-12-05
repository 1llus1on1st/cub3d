#include "cub3d.h"

/*
Checks whether a line starts with a given identifier.
1.	Requires the identifier followed by at least one space
2.	Skips those spaces
3.	Returns a pointer to the content, or NULL when the line does not match
*/
static char	*match_header(char *line, char *id)
{
	int	len;

	len = ft_strlen(id);
	if (ft_strncmp(line, id, len) != 0)
		return (NULL);
	if (line[len] != ' ')
		return (NULL);
	while (line[len] == ' ')
		len++;
	return (&line[len]);
}

/*
Handles one header line (NO, SO, WE, EA, F or C).
1.	Matches the line against each identifier
2.	Stores the texture path or color in the scene
3.	Returns 0 when the line is not a header, which marks the map start
*/
static int	dispatch_header(char *line, t_scene *scene, t_seen *seen)
{
	char	*content;

	content = match_header(line, "NO");
	if (content)
		return (store_path(&scene->path_no, &seen->no, content, scene));
	content = match_header(line, "SO");
	if (content)
		return (store_path(&scene->path_so, &seen->so, content, scene));
	content = match_header(line, "WE");
	if (content)
		return (store_path(&scene->path_we, &seen->we, content, scene));
	content = match_header(line, "EA");
	if (content)
		return (store_path(&scene->path_ea, &seen->ea, content, scene));
	content = match_header(line, "F");
	if (content)
		return (store_color(&scene->floor_color, &seen->f, content, scene));
	content = match_header(line, "C");
	if (content)
		return (store_color(&scene->ceiling_color, &seen->c, content, scene));
	return (0);
}

/*
Parses all header lines before the map.
1.	Skips blank lines between headers
2.	Processes lines until one is not a header
3.	Exits with an error when any of the six elements is missing
4.	Returns the index of the first map line
*/
int	parse_headers(char **lines, t_scene *scene)
{
	t_seen	seen;
	int		i;

	ft_bzero(&seen, sizeof(t_seen));
	i = skip_blank_lines(lines, 0);
	while (lines[i] && dispatch_header(lines[i], scene, &seen))
		i = skip_blank_lines(lines, i + 1);
	if (!seen.no || !seen.so || !seen.we || !seen.ea || !seen.f || !seen.c)
		error_exit("missing scene element(s)", scene);
	return (i);
}
