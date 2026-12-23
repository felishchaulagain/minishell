# minishell

A custom Unix-like command shell written in C on Linux (WSL2 / Ubuntu) to learn operating system internals, process management, and terminal I/O.

## Current Features

- Interactive command loop with custom prompt
- External command execution via fork(), execvp(), and waitpid()
- Built-in cd command using chdir()
- Built-in exit command
- Command history navigation (Up/Down arrows) using termios raw mode
- Signal handling for ctrl+C 
- input/output redirections (> and <)
- quote parsing

## How to Compile & Run

```bash
gcc minishell.c -o minishell
./minishell
```


## Next plans
- adding multi command support.
- adding more i/0 redirections support.