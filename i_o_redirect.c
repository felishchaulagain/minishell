#include "minishell.h"

void redirect(char** args, char** input_file, char** output_file){

    *input_file = NULL;
    *output_file = NULL;
    int j = 0;

    for(int k = 0; args[k] != NULL; k++){
        if(strcmp(args[k], ">") == 0){
            if(args[k + 1] == NULL){
                fprintf(stderr, "> : Missing arguments after >");
                j = 0;
                break;
            }
            *output_file = args[k + 1];
            k++;
        }
        else if(strcmp(args[k], "<") == 0){
            if(args[k + 1] == NULL){
                fprintf(stderr, "< : Missing arguments after <");
                j = 0;
                break;
            }
            *input_file = args[k + 1];
            k++;
        }
        else{
            args[j++] = args[k];
        }
    }
    args[j] = NULL;
}

void redirect_apply(const char* input_file , const char* output_file){
    if(input_file != NULL){
        int fd = open(input_file, O_RDONLY); //fd is file descriptor
        if(fd < 0){
            perror("FD : error");
            exit(EXIT_FAILURE);
        }
        dup2(fd, STDIN_FILENO);
        close(fd);
    }
    if(output_file != NULL){
        int fd = open(output_file, O_WRONLY | O_CREAT | O_TRUNC, 0644);
        if(fd < 0){
            perror("FD : error");
            exit(EXIT_FAILURE);
        }
        dup2(fd, STDOUT_FILENO);
        close(fd);
    }
}