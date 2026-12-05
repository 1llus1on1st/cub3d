#include "cub3d.h"

/*
Returns a copy of a path without trailing spaces, tabs or carriage returns.
*/
static char	*trim_path(char *content)
{
	int	len;

	len = ft_strlen(content);
	while (len > 0 && (content[len - 1] == ' ' || content[len - 1] == '\t'
			|| content[len - 1] == '\r'))
		len--;
	return (ft_substr(content, 0, len));
}

/*
Checks that a file can be opened and read.
*/
static int	is_readable_file(char *path)
{
	int		fd;
	char	c;
	int		ret;

	fd = open(path, O_RDONLY);
	if (fd < 0)
		return (0);
	ret = read(fd, &c, 1);
	close(fd);
	return (ret >= 0);
}

/*
Stores a texture path in the scene.
1.	Exits with an error when the identifier was already seen
2.	Stores a trimmed copy of the path and marks the identifier as seen
3.	Exits with an error when the file is missing or unreadable
*/
int	store_path(char **field, int *seen, char *content, t_scene *scene)
{
	if (*seen)
		error_exit("duplicate texture identifier", scene);
	*field = trim_path(content);
	if (!*field)
		error_exit("allocation failed", scene);
	*seen = 1;
	if (!is_readable_file(*field))
		error_exit("texture file missing or unreadable", scene);
	return (1);
}

/*
Stores a floor or ceiling color in the scene.
1.	Exits with an error when the identifier was already seen
2.	Parses the color and exits with an error when it is invalid
3.	Marks the identifier as seen
*/
int	store_color(t_color *field, int *seen, char *content,
		t_scene *scene)
{
	if (*seen)
		error_exit("duplicate color identifier", scene);
	if (!parse_color(content, field))
		error_exit("invalid color format", scene);
	*seen = 1;
	return (1);
}
