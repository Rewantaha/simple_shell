# simple_shell

A small UNIX command line interpreter written in C, for the ALX low-level
programming curriculum. It reads a line, splits it into words, runs the
command, and repeats until the input ends.

## What it does

- Reads commands from standard input, or from a file given as the first
  argument.
- Prints a `$ ` prompt when standard input is a terminal.
- Looks commands up on `PATH` and runs them in a child process with `fork`
  and `execve`.
- Passes arguments through unchanged.
- Runs the builtins `cd`, `env`, `setenv`, `unsetenv`, `exit` and `help`.
- Keeps the exit status of the last command, which `exit` without an argument
  returns.
- Reports errors on standard error in the form `prog: line: command: message`,
  for example `./hsh: 3: ls-x: not found`.
- Survives `Ctrl-C`: the shell itself ignores `SIGINT` and children reset it,
  so interrupting a command returns to the prompt instead of killing the
  shell.

## Build

```sh
gcc -Wall -Werror -Wextra -pedantic -std=gnu89 *.c -o hsh
```

The project compiles with no warnings under those flags.

## Run

```sh
./hsh                      # interactive, reads from the terminal
echo "ls -l" | ./hsh       # one command from a pipe
./hsh commands.txt         # read commands from a file
```

Example session:

```
$ pwd
/home/rewan/simple_shell
$ cd /tmp
$ pwd
/tmp
$ echo hello world
hello world
$ nosuchcommand
./hsh: 5: nosuchcommand: not found
$ exit 3
```

## Builtins

| Command | What it does |
| --- | --- |
| `cd [dir]` | changes directory; with no argument it goes to `HOME`, with `-` it goes back to `OLDPWD` |
| `env` | prints the environment, one `NAME=value` per line |
| `setenv NAME VALUE [OVERWRITE]` | sets a variable; a third argument of `0` keeps an existing value |
| `unsetenv NAME` | removes a variable |
| `exit [status]` | leaves the shell; the status defaults to the last command's |
| `help` | lists the builtins |

## Files

```
main.c        entry point, the read and run loop
tokenize.c    splits a line into words
path.c        the PATH search
execute.c     fork, execve and wait for external commands
builtins.c    cd, env, setenv, unsetenv, exit, help
env.c         the shell's own copy of the environment
utils.c       string helpers and the error message format
shell.h       prototypes and the three shared globals
tests/        the behaviour test suite
```

## Tests

```sh
./tests/test_shell.sh
```

The script builds the shell with the flags above and runs 25 behaviour checks:
output of builtins and external commands, arguments, the `PATH` search,
`setenv` reaching child processes, `cd`, every error message and its exit
status, script file input, and the prompt on a terminal (through `script`,
when it is installed). It prints a line for each failure and a summary.

## Limitations

- No quoting, escaping, pipes, redirection, `&&`, `||`, `;` or job control.
  Words are split on spaces and tabs only.
- No command history, aliases, globbing or variable expansion.
- Environment changes made with `setenv` reach child processes but not the
  parent shell that started `./hsh`.

## License

MIT, see [LICENSE](LICENSE).
