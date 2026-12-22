#include "shell.h"

/**
 * parse_command - Split a command line into arguments
 * @buffer: Input command line, modified by the function
 *
 * Description: A word starting with # begins a comment, which is ignored
 *
 * Return: Array of arguments or NULL on failure
 */
char **parse_command(char *buffer)
{
	char **args;
	size_t i = 0;

	args = malloc((string_length(buffer) + 1) * sizeof(char *));
	if (args == NULL)
		return (NULL);

	while (1)
	{
		while (contains(BLANKS, *buffer))
		{
			*buffer = '\0';
			buffer++;
		}
		if (*buffer == '\0' || *buffer == '#')
			break;

		args[i] = buffer;
		i++;
		while (*buffer != '\0' && !contains(BLANKS, *buffer))
			buffer++;
	}

	args[i] = NULL;
	return (args);
}
