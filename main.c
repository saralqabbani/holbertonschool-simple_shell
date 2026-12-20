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
	char *buffer = NULL, *command;
	size_t size = 0;
	ssize_t length;
	unsigned long line = 0;
	int interactive, status = 0;

	(void)argc;
	interactive = isatty(STDIN_FILENO);

	while (1)
	{
		if (interactive)
			write(STDOUT_FILENO, "#cisfun$ ", 9);

		length = getline(&buffer, &size, stdin);
		if (length == -1)
		{
			if (interactive)
				write(STDOUT_FILENO, "\n", 1);
			break;
		}

		line++;
		command = strtok(buffer, " \t\r\n");
		if (command == NULL)
			continue;

		status = execute_command(command, argv[0], line);
	}

	free(buffer);
	return (status);
}
