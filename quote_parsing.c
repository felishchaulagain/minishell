#include "minishell.h"

void tokanizer(char* input, char** args){

    char* p = input;
    int i = 0;
    char mem;
    while(*p != '\0' && i < MAX_ARGS){

        while(*p == ' ') p++;

        if(*p == '\0') break;

        if(*p == '\'' || *p == '\"'){

            mem = *p;

            p++;

            args[i++] = p; 

            while(*p != mem && *p != '\0') p++;

            if(*p != '\0'){
                *p = '\0';
                p++;
            }

            continue;

        }

         args[i++] = p; 

        while(*p != ' ' && *p != '\0') p++;

        if(*p != '\0'){
                *p = '\0';
                p++;
            }
    }

    args[i] = NULL;

}