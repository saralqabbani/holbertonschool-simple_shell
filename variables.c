#include "shell.h"

/**
 * match_variable - Check if an environment entry is a given variable
 * @entry: Entry of the environment, as NAME=VALUE
 * @name: Name of the variable
 *
 * Return: Value in the entry or NULL if it is another variable
 */
static char *match_variable(char *entry, char *name)
{
	while (*name != '\0' && *entry == *name)
	{
		entry++;
		name++;
	}

	return (*name == '\0' && *entry == '=' ? entry + 1 : NULL);
}

/**
 * get_variable - Get the value of an environment variable
 * @name: Name of the variable
 *
 * Return: Value of the variable or NULL if it is not set
 */
char *get_variable(char *name)
{
	char *value;
	size_t i;

	for (i = 0; environ[i] != NULL; i++)
	{
		value = match_variable(environ[i], name);
		if (value != NULL)
			return (value);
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
	size_t i, count = 0;

	entry = malloc(string_length(name) + string_length(value) + 2);
	if (entry == NULL)
		return (-1);
	sprintf(entry, "%s=%s", name, value);

	while (environ[count] != NULL &&
	       match_variable(environ[count], name) == NULL)
		count++;
	if (environ[count] != NULL)
	{
		free(environ[count]);
		environ[count] = entry;
		return (0);
	}

	new = malloc((count + 2) * sizeof(char *));
	if (new == NULL)
	{
		free(entry);
		return (-1);
	}
	for (i = 0; i < count; i++)
		new[i] = environ[i];
	new[count] = entry;
	new[count + 1] = NULL;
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
	size_t i = 0;

	while (environ[i] != NULL && match_variable(environ[i], name) == NULL)
		i++;
	if (environ[i] == NULL)
		return;

	free(environ[i]);
	for (; environ[i] != NULL; i++)
		environ[i] = environ[i + 1];
}
