#include "shell.h"

/**
 * find_alias - Look for an alias
 * @alias: First alias of the list
 * @name: Name of the alias, which can be followed by other characters
 * @size: Number of characters in the name
 *
 * Return: Alias or NULL if it is not defined
 */
alias_t *find_alias(alias_t *alias, char *name, size_t size)
{
	size_t i;

	for (; alias != NULL; alias = alias->next)
	{
		i = 0;
		while (i < size && alias->name[i] == name[i])
			i++;
		if (i == size && alias->name[i] == '\0')
			return (alias);
	}

	return (NULL);
}

/**
 * set_alias - Define an alias or change its value
 * @shell: State of the shell
 * @name: Name of the alias, followed by = and its value
 * @size: Number of characters in the name
 *
 * Return: 0 on success or 1 on failure
 */
static int set_alias(shell_t *shell, char *name, size_t size)
{
	alias_t *alias = find_alias(shell->aliases, name, size);
	alias_t **last = &shell->aliases;
	char *value = duplicate_string(name + size + 1);

	if (value == NULL)
		return (1);
	if (alias != NULL)
	{
		free(alias->value);
		alias->value = value;
		return (0);
	}

	alias = malloc(sizeof(alias_t));
	name[size] = '\0';
	name = duplicate_string(name);
	if (alias == NULL || name == NULL)
	{
		free(alias);
		free(name);
		free(value);
		return (1);
	}

	alias->name = name;
	alias->value = value;
	alias->active = 0;
	alias->next = NULL;
	while (*last != NULL)
		last = &(*last)->next;
	*last = alias;
	return (0);
}

/**
 * alias_command - Built-in alias: print or define aliases
 * @args: Command and its arguments
 * @shell: State of the shell
 *
 * Return: 0 on success or 1 if an alias is not found
 */
int alias_command(char **args, shell_t *shell)
{
	alias_t *alias;
	size_t i, size;
	int status = 0;

	if (args[1] == NULL)
	{
		for (alias = shell->aliases; alias; alias = alias->next)
			printf("%s='%s'\n", alias->name, alias->value);
	}

	for (i = 1; args[i] != NULL; i++)
	{
		size = 0;
		while (args[i][size] != '\0' &&
		       (size == 0 || args[i][size] != '='))
			size++;

		alias = find_alias(shell->aliases, args[i], size);
		if (args[i][size] == '=')
			status |= set_alias(shell, args[i], size);
		else if (alias != NULL)
			printf("%s='%s'\n", alias->name, alias->value);
		else
		{
			fprintf(stderr, "alias: %s not found\n", args[i]);
			status = 1;
		}
	}

	fflush(stdout);
	return (status);
}

/**
 * free_aliases - Free a list of aliases
 * @alias: First alias of the list
 */
void free_aliases(alias_t *alias)
{
	alias_t *next;

	while (alias != NULL)
	{
		next = alias->next;
		free(alias->name);
		free(alias->value);
		free(alias);
		alias = next;
	}
}

/**
 * run_alias - Run a command whose name is an alias
 * @alias: Alias to replace with its value
 * @rest: Text that follows the name of the command
 * @shell: State of the shell
 */
void run_alias(alias_t *alias, char *rest, shell_t *shell)
{
	size_t length = string_length(alias->value);
	size_t size = string_length(rest) + 1;
	char *text = malloc(length + size);

	if (text == NULL)
	{
		shell->status = 1;
		return;
	}

	copy_characters(text, alias->value, length);
	copy_characters(text + length, rest, size);

	/* An alias is not replaced again inside its own value */
	alias->active = 1;
	run_line(text, shell);
	alias->active = 0;
	free(text);
}
