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
