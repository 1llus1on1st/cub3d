#include "cub3d.h"

/*
Counts the lines in a string.
1.	Counts each newline
2.	Counts a last line that has no trailing newline
*/
static int	count_lines(char *raw)
{
	int	i;
	int	count;

	i = 0;
	count = 0;
	while (raw[i])
	{
		if (raw[i] == '\n')
			count++;
		i++;
	}
	if (i > 0 && raw[i - 1] != '\n')
		count++;
	return (count);
}

/*
Frees the first count lines and the array holding them.
*/
static void	free_lines(char **lines, int count)
{
	int	i;

	i = 0;
	while (i < count)
	{
		free(lines[i]);
		i++;
	}
	free(lines);
}

/*
Fills the lines array with substrings split on newlines.
1.	Copies each line without its newline
2.	Ends the array with NULL
3.	Frees everything and returns -1 on allocation failure
4.	Returns the number of lines
*/
static int	fill_lines(char **lines, char *raw)
{
	int	i;
	int	start;
	int	n;

	i = 0;
	start = 0;
	n = 0;
	while (raw[i] || start < i)
	{
		if (raw[i] == '\n' || !raw[i])
		{
			lines[n] = ft_substr(raw, start, i - start);
			if (!lines[n])
				return (free_lines(lines, n), -1);
			n++;
			start = i + 1;
		}
		if (raw[i])
			i++;
	}
	lines[n] = NULL;
	return (n);
}

/*
Splits a raw file string into an array of lines.
1.	Allocates the array for the counted lines plus a NULL terminator
2.	Fills it with one string per line
3.	Returns NULL on failure
*/
char	**split_lines(char *raw)
{
	char	**lines;

	lines = malloc(sizeof(char *) * (count_lines(raw) + 1));
	if (!lines)
		return (NULL);
	if (fill_lines(lines, raw) < 0)
		return (NULL);
	return (lines);
}
