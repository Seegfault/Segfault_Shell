#include "builtins.h"
#include "shell.h"

static struct {
    const char *name;
    int (*fn)(Shell_state *, char **);
} builtins[] = {
    {"pwd",  builtin_pwd},
    {"cd",   builtin_cd},
    {"exit", builtin_exit},
};


int run_builtin(Shell_state *sh , char **argv){

	int i =0;

	size_t n = sizeof(builtins) / sizeof(builtins[0]);

	while(i < n ){

		if(strcmp(builtins[i].name, argv[0]) == 0){
			return builtins[i].fn(sh , argv);
		}
		i++;
	}

	return  -1;

}


// implementation of the pwd command
int  builtin_pwd(Shell_state *sh , char **av){
	
	char *cwd = getcwd(NULL, 0);

	if(cwd == NULL){
		perror("pwd");
		return 1;
	}

	printf("%s\n" , cwd);

	free(cwd);
	return 0;

}

// implementation of the cd command
int  builtin_cd(Shell_state *sh , char **av){
	
	const char *target = NULL;

	// checking if the first argv exit
	if(av[1] == NULL){
		target = getenv("HOME");
	}else{
		target = av[1];
	}
	
	// here we need to check if there is too many args	
	if(av[2] != NULL){
		printf("cd: too many args :|\n");
		return 1;
	}	

	if(target == NULL){
		perror("cd");
		return 1;
	}

	if(chdir(target) == -1){
		perror("cd");
		return 1;
	}
	return 0;
}

// implementation of the exit command
int  builtin_exit(Shell_state *sh , char **av){
		
	long value;
	char *endptr;
	int code;

	if(av[1] == NULL){
		code = sh->last_status;
	}else {
		errno = 0;
		value = strtol(av[1] , &endptr , 10);
	
		if(*endptr != 0){
			printf("exit : not a number\n");
			return 1;
		}
		
		if(errno == ERANGE){
			printf("exit: out of range\n");
			return 1;
		}

		code = (int)value;
	}

	
	sh->last_status = code;
	sh->running =0;

	return 0;
}














