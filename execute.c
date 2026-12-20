#include "shell.h"

/**
 * execution_error - Report an execution error
 * @command: Command that failed
 * @name: Name of the shell
 * @line: Current input line number
 */
static void execution_error(char *command, char *name,
			    unsigned long line)
{
	int error = errno;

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

/**
 * execute_command - Execute a command in a child process
 * @args: Command and its arguments
 * @name: Name of the shell
 * @line: Current input line number
 *
 * Return: Exit status of the command
 */
int execute_command(char **args, char *name, unsigned long line)
{
	pid_t pid;
	int status;

	pid = fork();
	if (pid == -1)
	{
		perror(name);
		return (1);
	}

	if (pid == 0)
	{
		execve(args[0], args, environ);
		execution_error(args[0], name, line);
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
