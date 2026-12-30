#ifndef SPLIT_H
#define SPLIT_H

#include <stddef.h>

// this is function will parse the line and return a 2d array ["cd" ,"/tmp"];
char **split_whitespace(const char *line , size_t *out_argc);
// this is function is makeing sure to free al the argv elemnts
void free_argv(char **argv);






#endif
