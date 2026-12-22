#include "shell.h"

/**
 * copy_environment - Replace environ with an allocated copy
 *
 * Return: 0 on success or -1 on failure
 */
int copy_environment(void)
{
	char **copy;
	size_t i, count = 0;

	while (environ != NULL && environ[count] != NULL)
		count++;

	copy = malloc((count + 1) * sizeof(char *));
	if (copy == NULL)
		return (-1);

	for (i = 0; i < count; i++)
	{
		copy[i] = duplicate_string(environ[i]);
		if (copy[i] == NULL)
		{
			while (i > 0)
				free(copy[--i]);
			free(copy);
			return (-1);
		}
	}

	copy[count] = NULL;
	environ = copy;
	return (0);
}

/**
 * free_environment - Free the environment made by copy_environment
 */
void free_environment(void)
{
	size_t i;

	for (i = 0; environ[i] != NULL; i++)
		free(environ[i]);
	free(environ);
	environ = NULL;
}
