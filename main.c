#include "shell.h"

/**
 * open_input - Choose where the commands are read from
 * @argc: Number of command line arguments
 * @argv: Array of command line arguments
 * @shell: State of the shell
 *
 * Return: 0 on success or 127 if the file cannot be opened
 */
static int open_input(int argc, char **argv, shell_t *shell)
{
	if (argc < 2)
	{
		shell->fd = STDIN_FILENO;
		shell->interactive = isatty(STDIN_FILENO);
		return (0);
	}

	shell->fd = open(argv[1], O_RDONLY | O_CLOEXEC);
	if (shell->fd == -1)
	{
		fprintf(stderr, "%s: 0: Can't open %s\n", argv[0], argv[1]);
		return (127);
	}

	return (0);
}

/**
 * main - Entry point of the simple shell
 * @argc: Number of command line arguments
 * @argv: Array of command line arguments
 *
 * Return: Exit status of the last command
 */
int main(int argc, char **argv)
{
	shell_t shell = {NULL, 0, 0, 0, 0, 0, NULL};
	char *buffer;

	shell.name = argv[0];
	shell.status = open_input(argc, argv, &shell);
	if (shell.status != 0)
		return (shell.status);
	if (copy_environment() == -1)
		return (1);

	while (!shell.done)
	{
		if (shell.interactive)
			write(STDOUT_FILENO, "#cisfun$ ", 9);

		buffer = read_line(shell.fd);
		if (buffer == NULL)
		{
			if (shell.interactive)
				write(STDOUT_FILENO, "\n", 1);
			break;
		}

		shell.line++;
		run_line(buffer, &shell);
		free(buffer);
	}

	if (shell.fd != STDIN_FILENO)
		close(shell.fd);
	free_aliases(shell.aliases);
	free_environment();
	return (shell.status);
}
