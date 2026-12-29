#include "shell.h"


int main(){

    char *line = NULL;
    ssize_t n =0;
    size_t cap = 0; 
    
    while(1){

        printf("my_shell >");

        n  = getline(&line , &cap, stdin);
        
        if(n < 0){
            printf("shell out :(\n");
            free(line);
            break;
        }

        if(n > 0 && line[n - 1] == '\n'){
            line[ n - 1] = 0;
        }

        printf("READ [%s]\n" , line);

    }  



}