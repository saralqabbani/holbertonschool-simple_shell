#include "shell.h"

/**
 * main - Entry point of the simple shell
 * @argc: Number of command line arguments
 * @argv: Array of command line arguments
 *
 * Return: Exit status of the last command
 */
int main(int argc, char **argv)
{
	char *buffer = NULL, **args;
	size_t size = 0;
	unsigned long line = 0;
	int interactive, status = 0;

	(void)argc;
	interactive = isatty(STDIN_FILENO);

	while (1)
	{
		if (interactive)
			write(STDOUT_FILENO, "#cisfun$ ", 9);

		if (getline(&buffer, &size, stdin) == -1)
		{
			if (interactive)
				write(STDOUT_FILENO, "\n", 1);
			break;
		}

		line++;
		args = parse_command(buffer);
		if (args == NULL)
		{
			free(buffer);
			return (1);
		}
		if (args[0] != NULL && strcmp(args[0], "exit") == 0)
		{
			free(args);
			break;
		}
		if (args[0] != NULL)
			status = execute_command(args, argv[0], line);
		free(args);
	}

	free(buffer);
	return (status);
}
