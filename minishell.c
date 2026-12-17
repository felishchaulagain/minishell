#include <stdio.h>
#include <string.h>
#include <sys/types.h>
#include <unistd.h>
#include <stdlib.h>
#include <sys/wait.h>
#include <termios.h>

#define MAX_INPUT 1024
#define MAX_ARGS 64
#define MAX_HISTORY 100
#define MAX_COMMAND_LINES 1024

static char history[MAX_HISTORY][MAX_COMMAND_LINES];
static int history_count = 0;
static int current_index = 0;
static struct termios orignal_termios;
static int orig_saved = 0;

void disable_raw_mode(){
    if (orig_saved) {
        tcsetattr(STDIN_FILENO, TCSAFLUSH, &orignal_termios);
    }

}

void enable_raw_mode(){
    if (!orig_saved) {
        tcgetattr(STDIN_FILENO, &orignal_termios);
        atexit(disable_raw_mode);
        orig_saved = 1;
    }

    struct termios raw = orignal_termios;
    raw.c_lflag &= ~(ECHO | ICANON);
    raw.c_cc[VMIN] = 1;
    raw.c_cc[VTIME] = 0;

    tcsetattr(STDIN_FILENO, TCSAFLUSH, &raw);
}

void add_to_history(char const *cmd){ // storing commands in history

    if(history_count < MAX_HISTORY){
        strncpy(history[history_count], cmd, MAX_COMMAND_LINES-1);
        history[history_count][MAX_COMMAND_LINES-1] = '\0';
        history_count++;
    }
    current_index = history_count;
}

const char *get_history_up(){ // up arrow executing function
    if(current_index > 0){
        current_index--;
        return history[current_index];
    }
    return NULL;
}

const char *get_history_down(){ // down arrow executing function
    if(current_index < history_count-1){
        current_index++;
        return history[current_index];
    }
    else{
        current_index = history_count;
        return "";
    }
}

void print_history(){ // direct history printing function
    for(int i=0; i < history_count; i++){
        printf("%s\n",history[i]);
    }
}

void read_input(char* buffer){
    int len = 0;
    buffer[0] = '\0';
    current_index = history_count;
    enable_raw_mode();

    char c;

    while(read(STDIN_FILENO, &c, 1) == 1){
        if(c == '\n'){
            buffer[len] = '\0';
            printf("\n");
            break;
        }
        else if(c == 127 || c == '\b'){
            if(len > 0){
                len--;
                buffer[len] = '\0';
                printf("\b \b");
                fflush(stdout);
            }
        }
        else if(c == 27){
            char seq[2];
            if(read(STDIN_FILENO, &seq[0], 1) == 1 && read(STDIN_FILENO, &seq[1], 1) == 1){
                if(seq[0] == '['){
                    if(seq[1] == 'A'){
                        const char* prevcmd = get_history_up();

                        if(prevcmd){
                            for(int i = 0; i < len; i++)printf("\b \b");
                            len = snprintf(buffer, MAX_INPUT, "%s", prevcmd);
                            printf("%s",buffer);
                            fflush(stdout);
                        }
                    }
                    else if(seq[1] == 'B'){
                        const char* nextcmd = get_history_down();

                        if(nextcmd){
                            for(int i = 0; i < len; i++)printf("\b \b");
                            len = snprintf(buffer, MAX_INPUT, "%s", nextcmd);
                            printf("%s",buffer);
                            fflush(stdout);
                        }
                    }
                }
            }
        }
        else{
            if(len < MAX_INPUT-1){
                buffer[len] = c;
                len++;
                buffer[len] = '\n';
                write(STDOUT_FILENO, &c, 1); 
            }
        }
    }
}
 
/*main function*/
int main(){

    char input[MAX_INPUT];
    char* args[MAX_ARGS];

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