#include "cub3d.h"

/*
Parses one color number from a string.
1.	Reads consecutive digits and builds the value
2.	Returns NULL when the value exceeds 255 or there are no digits
3.	Stores the value and returns the pointer after the digits
*/
static char	*parse_component(char *s, int *out)
{
	int	value;
	int	digits;

	value = 0;
	digits = 0;
	while (*s >= '0' && *s <= '9')
	{
		value = value * 10 + (*s - '0');
		if (value > 255)
			return (NULL);
		digits++;
		s++;
	}
	if (digits == 0)
		return (NULL);
	*out = value;
	return (s);
}

/*
Skips spaces and tabs and returns the next character pointer.
*/
static char	*skip_spaces(char *s)
{
	while (*s == ' ' || *s == '\t')
		s++;
	return (s);
}

/*
Parses one color number surrounded by optional whitespace.
1.	Skips leading spaces
2.	Parses the number
3.	Skips trailing spaces and returns the new position, or NULL on failure
*/
static char	*next_component(char *s, int *out)
{
	s = skip_spaces(s);
	s = parse_component(s, out);
	if (!s)
		return (NULL);
	return (skip_spaces(s));
}

/*
Parses an "R,G,B" color line into a t_color.
1.	Reads three numbers separated by commas
2.	Requires nothing after the last number
3.	Returns 1 when valid and 0 otherwise
*/
int	parse_color(char *content, t_color *color)
{
	content = next_component(content, &color->r);
	if (!content || *content != ',')
		return (0);
	content = next_component(content + 1, &color->g);
	if (!content || *content != ',')
		return (0);
	content = next_component(content + 1, &color->b);
	if (!content || *content != '\0')
		return (0);
	return (1);
}
