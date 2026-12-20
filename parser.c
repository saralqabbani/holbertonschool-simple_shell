#include "shell.h"

/**
 * parse_command - Split a command line into arguments
 * @buffer: Input command line
 *
 * Return: Array of arguments or NULL on failure
 */
char **parse_command(char *buffer)
{
	char **args, *token;
	size_t i = 0;

	args = malloc((strlen(buffer) + 1) * sizeof(char *));
	if (args == NULL)
		return (NULL);

	token = strtok(buffer, " \t\r\n");
	while (token != NULL)
	{
		args[i] = token;
		i++;
		token = strtok(NULL, " \t\r\n");
	}

	args[i] = NULL;
	return (args);
}
