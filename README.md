# Simple Shell

## Description

Simple Shell is a UNIX command-line interpreter written in C
as part of the Holberton School curriculum.

The project demonstrates process creation, command execution,
environment variables, and memory management.

## Requirements

- Ubuntu 20.04 LTS
- GCC compiler
- Betty coding style

## Compilation

```bash
gcc -Wall -Werror -Wextra -pedantic -std=gnu89 *.c -o hsh
```

## Interactive Mode

```bash
./hsh
```

## Non-Interactive Mode

```bash
echo "/bin/ls" | ./hsh
```

## File Mode

```bash
./hsh commands.txt
```

## Built-in Commands

- `exit [STATUS]`: exit the shell
- `env`: print the environment
- `setenv VARIABLE VALUE`: add or change an environment variable
- `unsetenv VARIABLE`: remove an environment variable
- `cd [DIRECTORY]`: change directory, `cd -` goes back

- `alias [NAME[='VALUE'] ...]`: print or define aliases

## Syntax

- `;` separates commands, `&&` and `||` run the next one depending on
  the status of the previous one
- `$NAME`, `$?` (last exit status) and `$$` (process ID) are replaced
- `'text'` and `"text"` keep blanks inside one argument

Everything after a word starting with `#` is a comment.

## Project Goals

- Read and interpret user commands.
- Execute programs using execve.
- Create child processes using fork.
- Wait for child processes to terminate.
- Handle the PATH environment variable.
- Support interactive and non-interactive modes.
- Manage memory correctly.

## Manual

```bash
man ./man_1_simple_shell
```

## Authors

See the AUTHORS file for the list of contributors.
