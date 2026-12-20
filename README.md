# minishell

A custom Unix-like command shell written in C on Linux (WSL2 / Ubuntu) to learn operating system internals, process management, and terminal I/O.

## Current Features

- Interactive command loop with custom prompt
- External command execution via fork(), execvp(), and waitpid()
- Built-in cd command using chdir()
- Built-in exit command
- Command history navigation (Up/Down arrows) using termios raw mode
- Signal handling for ctrl+C 

## How to Compile & Run

```bash
gcc minishell.c -o minishell
./minishell
```


## Next plans

- I/O redirection (> and <)
- Pipes (|)
- Quote parsing for arguments with spaces
