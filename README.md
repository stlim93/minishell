*This project has been created as part of the 42 curriculum by cltan, stelim.*

# Minishell

## Description

Minishell is a simple Unix shell implementation built as part of the 42 curriculum.
The goal is to recreate core bash functionality — from parsing user input to executing
commands with pipes, redirections, and environment variable expansion. Through this
project we gained extensive knowledge of processes, file descriptors, and Unix system calls.

**Features:**
- Interactive prompt with command history
- Single and double quote handling
- Environment variable expansion (`$VAR`, `$?`)
- Pipes (`|`) connecting command input/output
- Redirections (`<`, `>`, `>>`, `<<`)
- Signal handling (`ctrl-C`, `ctrl-D`, `ctrl-\`)
- Built-in commands: `echo`, `cd`, `pwd`, `export`, `unset`, `env`, `exit`

## Instructions

**Requirements:**
- GCC compiler
- GNU Make
- readline library (`libreadline-dev`)

**Compilation:**
```bash
make
```

**Run:**
```bash
./minishell
```

**Clean:**
```bash
make clean    # remove object files
make fclean   # remove object files and binary
make re       # recompile everything
```

## Resources

- `man bash` — bash reference for expected behaviour
- `man 2 fork`, `man 2 execve`, `man 2 pipe`, `man 2 dup2` — Unix system calls
- `man 3 readline` — readline library
- `man 2 waitpid`, `man 2 sigaction` — process and signal management
- Bash Manual: https://www.gnu.org/software/bash/manual/bash.html
