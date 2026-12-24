#include "minishell.h"

void exec_pipe(char** cmd1, char** cmd2){

    int fd[2];
    if(pipe(fd) == -1){
        perror("Pipe: error");
        return;
    } 

    pid_t pid1 = fork();

    if(pid1 == 0){
        signal(SIGINT, SIG_DFL);
        close(fd[0]);
        dup2(fd[1], STDOUT_FILENO);
        close(fd[1]);
        execvp(cmd1[0], cmd1);
        perror("Execpv error");
        exit(EXIT_FAILURE);
    }
    else if(pid1 < 0){
        perror("Fork failure");
        close(fd[0]);
        close(fd[1]);
        return;
    }

    pid_t pid2 = fork();

    if(pid2 == 0){
        signal(SIGINT, SIG_DFL);
        close(fd[1]);
        dup2(fd[0], STDIN_FILENO);
        close(fd[0]);
        execvp(cmd2[0], cmd2);
        perror("Execpv error");
        exit(EXIT_FAILURE);
    }
    else if(pid2 < 0){
    perror("Fork failure");
    close(fd[0]);
    close(fd[1]);
    waitpid(pid1, NULL, 0);
    return;
}

    close(fd[0]);
    close(fd[1]);

    waitpid(pid1, NULL, 0);
    waitpid(pid2, NULL, 0);

}