#ifndef SHELL_H
#define SHELL_H

#include <stdio.h>
#include <stdlib.h>
#include <unistd.h>
#include <string.h>
#include <fcntl.h>
#include <sys/types.h>
#include <sys/stat.h>
#include <sys/wait.h>
#include <errno.h>

#define BLANKS " \t\r\n"
#define READ_SIZE 1024
#define PATH_SIZE 4096
#define EXIT_LIMIT 2147483647UL

/**
 * struct shell_s - State of the running shell
 * @name: Name of the shell, used in error messages
 * @line: Current input line number
 * @fd: File descriptor the commands are read from
 * @interactive: 1 if a prompt must be printed, 0 otherwise
 * @status: Exit status of the last command
 * @done: 1 when the shell must stop, 0 otherwise
 */
typedef struct shell_s
{
	char *name;
	unsigned long line;
	int fd;
	int interactive;
	int status;
	int done;
} shell_t;

extern char **environ;

/* input.c, parser.c, execute.c and path.c */
char *read_line(int fd);
char **parse_command(char *buffer);
int execute_command(char **args, shell_t *shell);
char *find_command(char *command);

/* builtins.c and cd.c */
int run_builtin(char **args, shell_t *shell);
int change_directory(char **args, shell_t *shell);

/* strings.c */
size_t string_length(char *string);
int strings_equal(char *first, char *second);
int contains(char *string, char character);
void copy_characters(char *destination, char *source, size_t size);
char *duplicate_string(char *string);

/* environment.c and variables.c */
int copy_environment(void);
void free_environment(void);
char *get_variable(char *name);
int set_variable(char *name, char *value);
void remove_variable(char *name);

#endif
