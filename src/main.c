#include "shell.h"
#include "split.h"
#include <stddef.h>
#include <stdio.h>

int main(){

    char *line = NULL;
    ssize_t n =0;
    size_t cap = 0; 
	size_t out_argc =0;
	char **argv= NULL;
	Shell_state sh;
	sh.running =1;
	sh.last_status =0;


    while(sh.running){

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

        //printf("READ [%s]\n" , line);
		argv = split_whitespace(line, &out_argc);		
	
		free_argv(argv);
    }  



}
