#include "get_next_line.h"

static char	*read_step(int fd, char *buf, char *stash, ssize_t *read_byte)
{
	char	*temp;

	*read_byte = read(fd, buf, BUFFER_SIZE);
	if (*read_byte < 0)
	{
		free(stash);
		return (NULL);
	}
	buf[*read_byte] = '\0';
	temp = ft_strjoin(stash, buf);
	free(stash);
	return (temp);
}

static char	*read_file(int fd, char *stash)
{
	char	*buf;
	ssize_t	read_byte;

	buf = malloc(BUFFER_SIZE + 1);
	if (!buf)
	{
		free(stash);
		return (NULL);
	}
	read_byte = 61;
	while (read_byte > 0 && !ft_strchr(stash, '\n'))
	{
		stash = read_step(fd, buf, stash, &read_byte);
		if (!stash)
			break ;
	}
	free(buf);
	return (stash);
}

char	*get_next_line(int fd)
{
	static char	*stash;
	char		*line;

	if (fd < 0 || BUFFER_SIZE <= 0)
		return (NULL);
	stash = read_file(fd, stash);
	if (!stash)
		return (NULL);
	line = get_line(stash);
	if (!line)
	{
		free(stash);
		stash = NULL;
		return (NULL);
	}
	stash = ft_next(stash);
	return (line);
}
