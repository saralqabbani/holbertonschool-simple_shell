#include "shell.h"

/**
 * exit_shell - Built-in exit: stop the shell
 * @args: Command and its arguments
 * @shell: State of the shell
 *
 * Return: Exit status of the shell
 */
static int exit_shell(char **args, shell_t *shell)
{
	unsigned long number = 0;
	size_t i;

	if (args[1] == NULL)
	{
		shell->done = 1;
		return (shell->status);
	}

	for (i = 0; args[1][i] >= '0' && args[1][i] <= '9' &&
	     number <= EXIT_LIMIT; i++)
		number = number * 10 + (args[1][i] - '0');

	if (i == 0 || args[1][i] != '\0' || number > EXIT_LIMIT)
	{
		fprintf(stderr, "%s: %lu: exit: Illegal number: %s\n",
			shell->name, shell->line, args[1]);
		/* Like sh, only an interactive shell survives this error */
		shell->done = !shell->interactive;
		return (2);
	}

	shell->done = 1;
	return (number & 255);
}

/**
 * print_env - Built-in env: print the current environment
 *
 * Return: Always 0
 */
static int print_env(void)
{
	size_t i;

	for (i = 0; environ[i] != NULL; i++)
		printf("%s\n", environ[i]);
	fflush(stdout);

	return (0);
}

/**
 * set_env - Built-in setenv: add or change an environment variable
 * @args: Command and its arguments
 * @shell: State of the shell
 *
 * Return: 0 on success or 1 on failure
 */
static int set_env(char **args, shell_t *shell)
{
	char *error = NULL;

	if (args[1] == NULL || args[2] == NULL || args[3] != NULL)
		error = "Usage: setenv VARIABLE VALUE";
	else if (contains(args[1], '='))
		error = "Invalid variable name";
	else if (set_variable(args[1], args[2]) == -1)
		error = "Out of memory";

	if (error == NULL)
		return (0);

	fprintf(stderr, "%s: %lu: setenv: %s\n",
		shell->name, shell->line, error);
	return (1);
}

/**
 * unset_env - Built-in unsetenv: remove an environment variable
 * @args: Command and its arguments
 * @shell: State of the shell
 *
 * Return: 0 on success or 1 on failure
 */
static int unset_env(char **args, shell_t *shell)
{
	char *error = NULL;

	if (args[1] == NULL || args[2] != NULL)
		error = "Usage: unsetenv VARIABLE";
	else if (contains(args[1], '='))
		error = "Invalid variable name";

	if (error == NULL)
	{
		remove_variable(args[1]);
		return (0);
	}

	fprintf(stderr, "%s: %lu: unsetenv: %s\n",
		shell->name, shell->line, error);
	return (1);
}

/**
 * run_builtin - Run a command if it is a built-in
 * @args: Command and its arguments
 * @shell: State of the shell
 *
 * Return: Exit status of the built-in or -1 if it is not a built-in
 */
int run_builtin(char **args, shell_t *shell)
{
	if (strings_equal(args[0], "exit"))
		return (exit_shell(args, shell));
	if (strings_equal(args[0], "env") && args[1] == NULL)
		return (print_env());
	if (strings_equal(args[0], "setenv"))
		return (set_env(args, shell));
	if (strings_equal(args[0], "unsetenv"))
		return (unset_env(args, shell));
	if (strings_equal(args[0], "cd"))
		return (change_directory(args, shell));
	if (strings_equal(args[0], "alias"))
		return (alias_command(args, shell));

	return (-1);
}
