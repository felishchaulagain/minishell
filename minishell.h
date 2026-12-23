#ifndef MINISHELL_H
#define MINISHELL_H

#include <stdio.h>
#include <string.h>
#include <sys/types.h>
#include <unistd.h>
#include <stdlib.h>
#include <sys/wait.h>
#include <termios.h>
#include <signal.h>
#include <fcntl.h>

#define MAX_INPUT 1024
#define MAX_ARGS 64
#define MAX_HISTORY 100
#define MAX_COMMAND_LINES 1024

//history.c
void add_to_history(char const *cmd);
const char *get_history_up();
const char *get_history_down();
void print_history();
void reset_history_index();

//input.c
void disable_raw_mode();
void enable_raw_mode();
void read_input(char* buffer);

//input/output redirecting
void redirect(char** args, char** input_file, char** output_file);
void redirect_apply(const char* input_file , const char* output_file);

//pipes
void exec_pipe(char** cmd1, char** cmd2);

//quote parsing
void tokanizer(char* input, char** args);

#endif