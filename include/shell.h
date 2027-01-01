#ifndef SHELL_H
#define SHELL_H



#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <unistd.h>
#include <stddef.h>
#include <errno.h>



// this struct will hold the stat of out sehll 
typedef struct {

	int last_status;
	int running;
}Shell_state;




int run_builtin(Shell_state *sh , char **argv);





#endif
