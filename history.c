#include "minishell.h"

static char history[MAX_HISTORY][MAX_COMMAND_LINES];
static int history_count = 0;
static int current_index = 0;

void reset_history_index(){
    current_index = history_count;
}

void add_to_history(char const *cmd){ // storing commands in history

    if(history_count < MAX_HISTORY){
        strncpy(history[history_count], cmd, MAX_COMMAND_LINES-1);
        history[history_count][MAX_COMMAND_LINES-1] = '\0';
        history_count++;
    }
    reset_history_index();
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
        reset_history_index();
        return "";
    }
}

void print_history(){ // direct history printing function
    for(int i=0; i < history_count; i++){
        printf("%s\n",history[i]);
    }
}
