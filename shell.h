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
#define QUOTES "'\""
#define READ_SIZE 1024
#define WORDS_SIZE 128
#define PATH_SIZE 4096
#define EXIT_LIMIT 2147483647UL

/**
 * struct alias_s - Alias of a command
 * @name: Name of the alias
 * @value: Text that replaces the name
 * @active: 1 while the alias is being replaced, 0 otherwise
 * @next: Next alias of the list
 */
typedef struct alias_s
{
	char *name;
	char *value;
	int active;
	struct alias_s *next;
} alias_t;

/**
 * struct words_s - Words of a command while they are being built
 * @text: Allocated text of the words, each one ended by '\0'
 * @length: Number of characters used in the text
 * @size: Number of characters allocated for the text
 * @count: Number of words
 * @open: 1 if the last word is not finished, 0 otherwise
 * @failed: 1 if there is not enough memory, 0 otherwise
 */
typedef struct words_s
{
	char *text;
	size_t length;
	size_t size;
	size_t count;
	int open;
	int failed;
} words_t;

/**
 * struct shell_s - State of the running shell
 * @name: Name of the shell, used in error messages
 * @line: Current input line number
 * @fd: File descriptor the commands are read from
 * @interactive: 1 if a prompt must be printed, 0 otherwise
 * @status: Exit status of the last command
 * @done: 1 when the shell must stop, 0 otherwise
 * @aliases: First alias of the list
 */
typedef struct shell_s
{
	char *name;
	unsigned long line;
	int fd;
	int interactive;
	int status;
	int done;
	alias_t *aliases;
} shell_t;

extern char **environ;

/* input.c, commands.c, parser.c, execute.c and path.c */
char *read_line(int fd);
void run_line(char *text, shell_t *shell);
char **parse_command(char *text, shell_t *shell);
int execute_command(char **args, shell_t *shell);
char *find_command(char *command);

/* builtins.c and cd.c */
int run_builtin(char **args, shell_t *shell);
int change_directory(char **args, shell_t *shell);

/* alias.c */
alias_t *find_alias(alias_t *alias, char *name, size_t size);
int alias_command(char **args, shell_t *shell);
void free_aliases(alias_t *alias);
void run_alias(alias_t *alias, char *rest, shell_t *shell);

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
