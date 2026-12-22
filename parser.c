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

	args = malloc((strlen(buffer) + 1) * sizeof(char *));
	if (args == NULL)
		return (NULL);

	buffer += strspn(buffer, " \t\r\n");
	while (*buffer != '\0' && *buffer != '#')
	{
		args[i] = buffer;
		i++;

		buffer += strcspn(buffer, " \t\r\n");
		if (*buffer != '\0')
		{
			*buffer = '\0';
			buffer++;
		}
		buffer += strspn(buffer, " \t\r\n");
	}

	args[i] = NULL;
	return (args);
}
