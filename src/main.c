#include "shell.h"
#include "split.h"
#include <stddef.h>
#include <stdio.h>
#include <stdlib.h>

int main(){

    char *line = NULL;
    ssize_t n =0;
    size_t cap = 0; 
	size_t out_argc =0;
	char **argv= NULL;
	Shell_state sh;
	sh.running =1;
	sh.last_status =0;
	int result =0;


    while(sh.running){

		
        printf(">");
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

		
		// lopping ont ther args to see if each match any command or no
		result = run_builtin(&sh, argv);
		

		// checking the result 
		if(result != -1){
			sh.last_status = result;
			printf("last status %d\n" , sh.last_status);
		}else {
			printf("%d  yep i gues it will need fork+ exceve\n", sh.last_status);
		}

		free_argv(argv);
    }  

	free(line);
}
