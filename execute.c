#include "shell.h"

/**
 * execution_error - Report an execution error
 * @command: Command that failed
 * @name: Name of the shell
 * @line: Current input line number
 * @error: Error number
 *
 * Return: Exit status matching the error
 */
static int execution_error(char *command, char *name,
	unsigned long line, int error)
{
	if (error == ENOENT || error == ENOTDIR)
	{
		fprintf(stderr, "%s: %lu: %s: not found\n",
			name, line, command);
		return (127);
	}

	fprintf(stderr, "%s: %lu: %s: %s\n",
		name, line, command, strerror(error));
	return (126);
}

/**
 * wait_child - Wait for a child process to terminate
 * @pid: Process ID of the child
 *
 * Return: Exit status of the child
 */
static int wait_child(pid_t pid)
{
	int status;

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

/**
 * execute_command - Run a built-in or a program
 * @args: Command and its arguments
 * @name: Name of the shell
 * @line: Current input line number
 *
 * Return: Exit status of the command
 */
int execute_command(char **args, char *name, unsigned long line)
{
	pid_t pid;
	char *file;
	int status;

	if (strcmp(args[0], "env") == 0 && args[1] == NULL)
		return (print_env());

	file = find_command(args[0]);
	if (file == NULL)
		return (execution_error(args[0], name, line, ENOENT));

	pid = fork();
	if (pid == -1)
	{
		perror(name);
		free(file);
		return (1);
	}

	if (pid == 0)
	{
		execve(file, args, environ);
		status = execution_error(args[0], name, line, errno);
		free(file);
		_exit(status);
	}

	free(file);
	return (wait_child(pid));
}
