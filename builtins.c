#include "shell.h"

/**
 * print_env - Print the current environment
 *
 * Return: Always 0
 */
int print_env(void)
{
	size_t i;

	for (i = 0; environ != NULL && environ[i] != NULL; i++)
		printf("%s\n", environ[i]);
	fflush(stdout);

	return (0);
}
