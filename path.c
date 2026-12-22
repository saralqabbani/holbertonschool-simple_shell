#include "shell.h"

/**
 * find_command - Find the file to execute for a command
 * @command: Command typed by the user
 *
 * Return: Allocated path of the file or NULL if it does not exist
 */
char *find_command(char *command)
{
	struct stat info;
	char *path, *file;
	size_t length;

	if (strchr(command, '/') != NULL)
	{
		if (stat(command, &info) == -1)
			return (NULL);
		file = malloc(strlen(command) + 1);
		return (file == NULL ? NULL : strcpy(file, command));
	}

	path = get_variable("PATH");
	while (path != NULL)
	{
		length = strcspn(path, ":");
		file = malloc(length + strlen(command) + 3);
		if (file == NULL)
			return (NULL);

		/* An empty entry in PATH means the current directory */
		if (length == 0)
			sprintf(file, "./%s", command);
		else
			sprintf(file, "%.*s/%s", (int)length, path, command);

		if (stat(file, &info) == 0 && S_ISREG(info.st_mode) &&
		    access(file, X_OK) == 0)
			return (file);

		free(file);
		path = path[length] == ':' ? path + length + 1 : NULL;
	}

	return (NULL);
}
