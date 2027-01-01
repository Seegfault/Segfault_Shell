#ifndef BUILTINS_H
#define BUILTINS_H



#include "shell.h"



int builtin_pwd(Shell_state *sh, char **argv);
int builtin_cd(Shell_state *sh, char **argv);
int builtin_exit(Shell_state *sh, char **argv);




#endif 

