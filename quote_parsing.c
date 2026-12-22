#include "minishell.h"


void tokenizing(char* input, char** args){

    //"   ls -la" => "' ',' ',' ','l','s','\0','-','l','a','\0'"
    // args[0],args[1],args[2]
    char *p = input;
    int i = 0;

    while(*p != '\0' && i < MAX_ARGS - 1){
        while(*p == ' ') 
        p++;

        if(*p == '\0'){
            break;
        }

        args[i++] = p;

        while(*p != ' ' && *p != '\0')
        p++;
        
        if(*p != '\0'){
            *p = '\0';
            p++;
        }
    }
    args[i] = NULL;

}