#include "shell.h"

/**
 * append - Add characters to the end of a line
 * @line: Allocated line, or NULL if it is still empty
 * @length: Length of the line, updated by the function
 * @text: Characters to add
 * @size: Number of characters to add
 *
 * Return: New allocated line or NULL on failure. The old line is freed
 */
static char *append(char *line, size_t *length, char *text, size_t size)
{
	char *new = malloc(*length + size + 1);

	if (new != NULL)
	{
		if (line != NULL)
			copy_characters(new, line, *length);
		copy_characters(new + *length, text, size);
		*length += size;
		new[*length] = '\0';
	}

	free(line);
	return (new);
}

/**
 * read_line - Read one line, calling read as little as possible
 * @fd: File descriptor to read from
 *
 * Return: Allocated line without its newline or NULL at the end of the input
 */
char *read_line(int fd)
{
	static char buffer[READ_SIZE];
	static size_t start, end;
	char *line = NULL;
	size_t length = 0, stop;
	ssize_t count;

	while (1)
	{
		if (start == end)
		{
			count = read(fd, buffer, READ_SIZE);
			if (count <= 0)
				return (line);
			start = 0;
			end = count;
		}

		stop = start;
		while (stop < end && buffer[stop] != '\n')
			stop++;
		line = append(line, &length, buffer + start, stop - start);
		start = stop;
		if (stop < end)
		{
			start++;
			return (line);
		}
		if (line == NULL)
			return (NULL);
	}
}
