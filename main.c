#include "minishell.h"
 
/*main function*/
int main(){

    char input[MAX_INPUT];
    char* args[MAX_ARGS];

    signal(SIGINT, SIG_IGN);

    while(1){
        printf("gazedi~@ ");
        fflush(stdout);

        read_input(input);

        add_to_history(input);

        if(strcmp(input, "printhistory") == 0){
            print_history();
            continue;
        }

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

        char* input_file = NULL;
        char* output_file = NULL;
        redirect(args, &input_file, &output_file);

        if(strcmp(args[0], "cd") == 0){ // condition for cd
            if(args[1] == NULL){
                perror("cd : missing arguments");
            }
            else if(chdir(args[1]) != 0){
                perror("Chdir failure");
            }
            continue;
        }

        pid_t pid = fork();

        if(pid == 0){ // child process
            signal(SIGINT,SIG_DFL);
            redirect_apply(input_file, output_file);
            execvp(args[0], args);
            perror("Execvp failure");
            exit(EXIT_FAILURE);

        }
        else if(pid > 0){ // parent process
            int status;
            waitpid(pid, &status, 0);
            // printf("Exit status %d\n",status);
        }
        
        else{ // fork error handling
            perror("Fork failure");
        }

    }
    return 0;
}

