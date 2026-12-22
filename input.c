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
			memcpy(new, line, *length);
		memcpy(new + *length, text, size);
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
	char *line = NULL, *newline;
	size_t length = 0, size;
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

		newline = memchr(buffer + start, '\n', end - start);
		size = end - start;
		if (newline != NULL)
			size = newline - (buffer + start);
		line = append(line, &length, buffer + start, size);
		start += size;
		if (newline != NULL)
			start++;
		if (line == NULL || newline != NULL)
			return (line);
	}
}
