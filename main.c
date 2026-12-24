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

        if(input[0] != '\0'){
            add_to_history(input);
        }

        if(strcmp(input, "printhistory") == 0){
            print_history();
            continue;
        }

        if(strcmp(input,"exit")==0){ //exit condition
            printf("Hope to see you soon!! :D \n");
            break;
        }

        //tokens sepration part now packed in function i made :D

        tokanizer(input, args);

        //fixes segmentation fault error when clicking enter without inputing :D
        if(args[0] == NULL) continue; 

        //pipe checking function
        int pipe_index = -1;
        for(int k = 0; args[k] != NULL; k++){

            if(strcmp(args[k], "|") == 0){

                pipe_index = k;

                args[pipe_index] = NULL;

                //making command 1 and command 2  ready to pass in execvp where it will ignore after null :D
                char** cmd1 = &args[0];
                char** cmd2 = &args[pipe_index + 1];

                if(cmd1[0] == NULL || cmd2[0] == NULL || strcmp(cmd2[0], "|") == 0){
                    perror("Pipe : Invalid Pipe , cant handle two pipes D:");
                }
                else{
                    exec_pipe(cmd1, cmd2);
                }
                break;
            }
        }
        if(pipe_index != -1) continue;


        char* input_file = NULL;
        char* output_file = NULL;
        redirect(args, &input_file, &output_file);

        if(args[0] == NULL) continue; 

        if(strcmp(args[0], "cd") == 0){ // condition for cd
            if(args[1] == NULL){
                fprintf(stderr, "cd : missing arguments\n");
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

