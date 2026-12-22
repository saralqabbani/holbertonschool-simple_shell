#include "shell.h"

/**
 * change_directory - Built-in cd: change the current directory
 * @args: Command and its arguments
 * @shell: State of the shell
 *
 * Description: Without argument, go to HOME. With -, go to OLDPWD and
 * print it. If that variable is not set, stay in the current directory
 *
 * Return: 0 on success, 1 or 2 on failure
 */
int change_directory(char **args, shell_t *shell)
{
	char old[PATH_SIZE], new[PATH_SIZE], *target = args[1];
	int back = target != NULL && strings_equal(target, "-");
	int known = getcwd(old, PATH_SIZE) != NULL;

	if (target == NULL)
		target = get_variable("HOME");
	else if (back)
		target = get_variable("OLDPWD");
	if (target == NULL || *target == '\0')
		target = ".";

	if (chdir(target) == -1)
	{
		fprintf(stderr, "%s: %lu: cd: can't cd to %s\n",
			shell->name, shell->line, target);
		return (2);
	}

	if (getcwd(new, PATH_SIZE) == NULL ||
	    (known && set_variable("OLDPWD", old) == -1) ||
	    set_variable("PWD", new) == -1)
	{
		perror(shell->name);
		return (1);
	}

	if (back)
	{
		printf("%s\n", new);
		fflush(stdout);
	}
	return (0);
}
