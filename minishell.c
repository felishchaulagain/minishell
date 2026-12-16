#include <stdio.h>
#include <string.h>
#include <sys/types.h>
#include <unistd.h>
#include <stdlib.h>
#include <sys/wait.h>


#define MAX_INPUT 1024
#define MAX_ARGS 64


int main(){
    char input[MAX_INPUT];
    char* args[MAX_ARGS];

    while(1){
        printf("gazedi~@ ");
        fflush(stdout);

        if(fgets(input, MAX_INPUT, stdin) == NULL){ //input reading error print
            
            perror("fgets error ");
            continue;
        }

        input[strcspn(input , "\n")] = '\0'; //removes \n from inpit and replaces with \0

        if(strcmp(input,"exit")==0){ //exit condition
            printf("Hope to see you soon!! :D \n");
            break;
        }

        //tokens sepration part

        char* token = strtok(input, " "); 
        int i = 0;

        while(token != NULL && i < MAX_ARGS ){
            args[i] = token;
            token = strtok(NULL, " ");
            i++;
        }

        args[i] = NULL;

        if(strcmp(args[0], "cd") == 0){
            if(args[1] == NULL){
                perror("cd : missing arguments");
            }
            else if(chdir(args[1]) != 0){
                perror("Chdir failure");
            }
            continue;
        }

        pid_t pid = fork();

        if(pid == 0){

            execvp(args[0], args);
            perror("Execvp failure");
            exit(EXIT_FAILURE);

        }
        else if(pid > 0){
            int status;
            waitpid(pid, &status, 0);
            // printf("Exit status %d\n",status);
        }
        
        else{
            perror("Fork failure");
        }

    }
    return 0;
}