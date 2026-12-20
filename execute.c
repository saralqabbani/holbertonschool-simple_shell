#include "shell.h"

/**
 * execute_command - Execute a command in a child process
 * @command: Command to execute
 * @name: Name used to invoke the shell
 * @line: Current input line number
 *
 * Return: Exit status of the command
 */
int execute_command(char *command, char *name, unsigned long line)
{
	pid_t pid;
	int status, error;
	char *args[2];

args[0] = command;
args[1] = NULL;

	pid = fork();
	if (pid == -1)
	{
		perror(name);
		return (1);
	}

	if (pid == 0)
	{
		execve(command, args, environ);
		error = errno;
		if (error == ENOENT || error == ENOTDIR)
		{
			fprintf(stderr, "%s: %lu: %s: not found\n",
				name, line, command);
			_exit(127);
		}
		fprintf(stderr, "%s: %lu: %s: %s\n",
			name, line, command, strerror(error));
		_exit(126);
	}

	while (waitpid(pid, &status, 0) == -1)
	{
		if (errno != EINTR)
			return (1);
	}

	if (WIFEXITED(status))
		return (WEXITSTATUS(status));
	if (WIFSIGNALED(status))
		return (128 + WTERMSIG(status));

	return (1);
}
