#include "minishell.h"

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

void read_input(char* buffer){
    int len = 0;
    buffer[0] = '\0';
    reset_history_index();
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
                buffer[len] = '\0';
                write(STDOUT_FILENO, &c, 1); 
            }
        }
    }
    disable_raw_mode();
}