#include "shell.h"

/**
 * find_operator - Find the first operator that is not between quotes
 * @text: Text to search. A comment is cut from it
 *
 * Return: Start of the operator or end of the text if there is none
 */
static char *find_operator(char *text)
{
	char quote = '\0', previous = ' ';

	for (; *text != '\0'; text++)
	{
		if (quote != '\0')
		{
			if (*text == quote)
				quote = '\0';
		}
		else if (contains(QUOTES, *text))
			quote = *text;
		else if (*text == ';' ||
			 (contains("&|", *text) && text[1] == *text))
			break;
		else if (*text == '#' && contains(BLANKS, previous))
		{
			*text = '\0';
			break;
		}
		previous = *text;
	}

	return (text);
}

/**
 * find_error - Look for an operator without a command
 * @text: Text to check
 *
 * Return: Unexpected symbol, as sh prints it, or NULL if the text is valid
 */
static char *find_error(char *text)
{
	char *end;
	int needed = 0;

	while (1)
	{
		end = find_operator(text);
		while (contains(BLANKS, *text))
			text++;

		if (*end == '\0')
			return (needed && text == end ? "end of file" : NULL);
		if (*end == ';' && end[1] == ';')
			return ("\";;\"");
		if (text == end && *end == ';')
			return ("\";\"");
		if (text == end)
			return (*end == '&' ? "\"&&\"" : "\"||\"");

		needed = *end != ';';
		text = end + (needed ? 2 : 1);
	}
}

/**
 * run_alias - Run a command whose name is an alias
 * @alias: Alias to replace with its value
 * @rest: Text that follows the name of the command
 * @shell: State of the shell
 */
static void run_alias(alias_t *alias, char *rest, shell_t *shell)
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

/**
 * run_command - Run one command, without operators
 * @text: Text of the command
 * @shell: State of the shell
 */
static void run_command(char *text, shell_t *shell)
{
	alias_t *alias;
	char **args;
	size_t size = 0;

	while (contains(BLANKS, *text))
		text++;
	if (*text == '\0')
		return;

	while (text[size] != '\0' && !contains(BLANKS, text[size]))
		size++;
	alias = find_alias(shell->aliases, text, size);
	if (alias != NULL && !alias->active)
	{
		run_alias(alias, text + size, shell);
		return;
	}

	args = parse_command(text, shell);
	if (args == NULL)
	{
		shell->status = 1;
		shell->done = 1;
		return;
	}

	shell->status = args[0] ? execute_command(args, shell) : 0;
	free(args[0]);
	free(args);
}

/**
 * run_line - Run the commands of a line, separated by ;, && or ||
 * @text: Text of the line, modified by the function
 * @shell: State of the shell
 */
void run_line(char *text, shell_t *shell)
{
	char *error = find_error(text), *end, operator = ';', next;

	if (error != NULL)
	{
		fprintf(stderr, "%s: %lu: Syntax error: %s unexpected\n",
			shell->name, shell->line, error);
		shell->status = 2;
		shell->done = !shell->interactive;
		return;
	}

	while (!shell->done)
	{
		end = find_operator(text);
		next = *end;
		*end = '\0';

		if (operator == ';' ||
		    (operator == '&') == (shell->status == 0))
			run_command(text, shell);

		if (next == '\0')
			break;
		text = end + (next == ';' ? 1 : 2);
		operator = next;
	}
}
