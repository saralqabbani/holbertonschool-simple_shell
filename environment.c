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
		copy[i] = malloc(strlen(environ[i]) + 1);
		if (copy[i] == NULL)
		{
			while (i > 0)
				free(copy[--i]);
			free(copy);
			return (-1);
		}
		strcpy(copy[i], environ[i]);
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

/**
 * get_variable - Get the value of an environment variable
 * @name: Name of the variable
 *
 * Return: Value of the variable or NULL if it is not set
 */
char *get_variable(char *name)
{
	size_t i, length = strlen(name);

	for (i = 0; environ[i] != NULL; i++)
	{
		if (strncmp(environ[i], name, length) == 0 &&
		    environ[i][length] == '=')
			return (environ[i] + length + 1);
	}

	return (NULL);
}

/**
 * set_variable - Add an environment variable or change its value
 * @name: Name of the variable
 * @value: New value of the variable
 *
 * Return: 0 on success or -1 on failure
 */
int set_variable(char *name, char *value)
{
	char *entry, **new;
	size_t i = 0, length = strlen(name);

	entry = malloc(length + strlen(value) + 2);
	if (entry == NULL)
		return (-1);
	sprintf(entry, "%s=%s", name, value);

	while (environ[i] != NULL &&
	       strncmp(environ[i], entry, length + 1) != 0)
		i++;
	if (environ[i] != NULL)
	{
		free(environ[i]);
		environ[i] = entry;
		return (0);
	}

	new = malloc((i + 2) * sizeof(char *));
	if (new == NULL)
	{
		free(entry);
		return (-1);
	}
	memcpy(new, environ, i * sizeof(char *));
	new[i] = entry;
	new[i + 1] = NULL;
	free(environ);
	environ = new;
	return (0);
}

/**
 * remove_variable - Remove an environment variable if it is set
 * @name: Name of the variable
 */
void remove_variable(char *name)
{
	size_t i, length = strlen(name);

	for (i = 0; environ[i] != NULL; i++)
	{
		if (strncmp(environ[i], name, length) == 0 &&
		    environ[i][length] == '=')
			break;
	}
	if (environ[i] == NULL)
		return;

	free(environ[i]);
	for (; environ[i] != NULL; i++)
		environ[i] = environ[i + 1];
}
