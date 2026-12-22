#include "shell.h"

/**
 * execution_error - Report an execution error
 * @command: Command that failed
 * @shell: State of the shell
 * @error: Error number
 *
 * Return: Exit status matching the error
 */
static int execution_error(char *command, shell_t *shell, int error)
{
	if (error == ENOENT || error == ENOTDIR)
	{
		fprintf(stderr, "%s: %lu: %s: not found\n",
			shell->name, shell->line, command);
		return (127);
	}

	fprintf(stderr, "%s: %lu: %s: %s\n",
		shell->name, shell->line, command, strerror(error));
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
 * @shell: State of the shell
 *
 * Return: Exit status of the command
 */
int execute_command(char **args, shell_t *shell)
{
	pid_t pid;
	char *file;
	int status;

	status = run_builtin(args, shell);
	if (status != -1)
		return (status);

	file = find_command(args[0]);
	if (file == NULL)
		return (execution_error(args[0], shell, ENOENT));

	pid = fork();
	if (pid == -1)
	{
		perror(shell->name);
		free(file);
		return (1);
	}

	if (pid == 0)
	{
		execve(file, args, environ);
		status = execution_error(args[0], shell, errno);
		free(file);
		_exit(status);
	}

	free(file);
	return (wait_child(pid));
}
