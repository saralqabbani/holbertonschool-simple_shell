#ifndef SHELL_H
#define SHELL_H

#include <stdio.h>
#include <stdlib.h>
#include <unistd.h>
#include <string.h>
#include <sys/types.h>
#include <sys/stat.h>
#include <sys/wait.h>
#include <errno.h>

extern char **environ;

int execute_command(char **args, char *name, unsigned long line);
char **parse_command(char *buffer);
char *find_command(char *command);
int print_env(void);

#endif
