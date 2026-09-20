*This project has been created as part of the 42 curriculum by cltan, stelim.*

# Minishell

## Description

Minishell is a Unix shell implementation built as part of the 42 curriculum.
The goal is to understand how a shell works — from parsing user input to managing
processes, file descriptors, and environment variables.

**Features:**
- Interactive prompt with command history
- Single and double quote handling with variable expansion
- Environment variable expansion (`$VAR`, `$?`)
- Pipes and redirections (`<`, `>`, `>>`, `<<`)
- Signal handling (ctrl-C, ctrl-D, ctrl-backslash)
- Built-in commands: `echo -n`, `cd`, `pwd`, `export`, `unset`, `env`, `exit`

## Architecture

The shell processes input through a pipeline:
lexer → tokenisation → parser → expander → executor

- **Lexer** — tokenises raw input into typed tokens, handles quote state and concatenation
- **Parser** — validates token sequence, builds linked list of `t_cmd` nodes
- **Expander** — expands `$VAR` and `$?`; single quotes suppress expansion
- **Executor** — forks children for external commands; builtins run in parent process

One global variable (`g_signal`) stores the signal number only, as required by the subject.

## Signal Handling

Three signals are handled as per bash behaviour:

- **ctrl-C (SIGINT)** — displays a new prompt on a new line; exit status set to 130
- **ctrl-D (EOF)** — exits the shell cleanly
- **ctrl-backslash (SIGQUIT)** — ignored at prompt; terminates running child process

One global variable `g_signal` stores the received signal number. The signal handler
only writes to this variable and redraws the prompt — no shell data structures are
accessed from within the handler.

Child processes reset SIGINT and SIGQUIT to default behaviour before execve.

## Instructions

**Memory leaks:**

```bash
valgrind --leak-check=full --show-leak-kinds=all --track-fds=yes --show-reachable=yes --suppressions=readline.supp -s ./minishell
```

The `readline.supp` file at the project root suppresses known readline library leaks
which are explicitly exempted by the subject. All heap memory allocated by our code
is freed before exit.

```bash
make
./minishell
make clean
make fclean
make re
```

**Creating readline suppression**
```
{
   <rl_initialize_suppression>
   Memcheck:Leak
   ...
   fun:rl_initialize
}

{
   <rl_redisplay_suppression>
   Memcheck:Leak
   ...
   fun:rl_redisplay
}

{
   <rl_set_prompt_suppression>
   Memcheck:Leak
   ...
   fun:rl_set_prompt
}

{
   <readline_internal_char_suppression>
   Memcheck:Leak
   ...
   fun:readline_internal_char
}

{
   <readline_internal_teardown_suppression>
   Memcheck:Leak
   ...
   fun:readline_internal_teardown
}

{
   <add_history_suppression>
   Memcheck:Leak
   ...
   fun:add_history
}
```

## Resources

- [Bash manual](https://www.gnu.org/software/bash/manual/bash.html) — reference for expected behaviour
- `man 2 fork`, `man 2 execve`, `man 2 pipe`, `man 2 dup2`, `man 2 sigaction`, `man 2 waitpid`