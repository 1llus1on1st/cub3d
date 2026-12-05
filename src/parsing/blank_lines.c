#include "cub3d.h"

/*
Checks whether a line contains only spaces and tabs.
*/
int	is_blank_line(char *line)
{
	int	i;

	i = 0;
	while (line[i] == ' ' || line[i] == '\t')
		i++;
	return (line[i] == '\0');
}

/*
Returns the index of the first non-blank line at or after index i.
*/
int	skip_blank_lines(char **lines, int i)
{
	while (lines[i] && is_blank_line(lines[i]))
		i++;
	return (i);
}
