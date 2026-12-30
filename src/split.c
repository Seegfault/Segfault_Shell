#include "split.h"
#include <stdio.h>
#include <stdlib.h>
#include <string.h>


// this function wil free arg elemnts
void free_argv(char **argv) {

	if (argv == NULL) return;
    for (int i = 0; argv[i] != NULL; i++)
        free(argv[i]);
    free(argv);

}




// this function will count how many words in the line 
size_t count_words(const char *line) {
    size_t count = 0;
    size_t i = 0;

    while (1) {
        while (line[i] == ' ' || line[i] == '\t')
            i++;

        if (line[i] == '\0')
            break;

        count++;

        while (line[i] != ' ' && line[i] != '\t' && line[i] != '\0')
            i++;
    }

    return count;
}  


char **split_whitespace(const char *line, size_t *out_argc) {

	int i = 0;
    int words_count = count_words(line);
    char **argv = malloc((words_count + 1) * sizeof(char *));
    int len = 0;
    int flag = 0;
    int k = 0;
    int start = 0;

    while (i < strlen(line)) {
        if (line[i] == ' ' || line[i] == '\t') {
            flag = 1;
        }

        if (flag == 0 && line[i] != ' ' && line[i] != '\t') {
            if (len == 0) start = i;
            len++;
        } else {
            while (line[i] == ' ' || line[i] == '\t') i++;
            if (len > 0) {
                argv[k] = malloc(len + 1);
                memcpy(argv[k], line + start, len);
                argv[k][len] = '\0';
                k++;
            }
            flag = 0;
            len = 0;
            i--;
        }
        i++;
    }

    if (len > 0) {
        argv[k] = malloc(len + 1);
        memcpy(argv[k], line + start, len);
        argv[k][len] = '\0';
        k++;
    }

    argv[k] = NULL;
    *out_argc = k;
    return argv;
}   













