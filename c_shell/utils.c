#include "cell.h"

int status = 0;

t_builtin g_builtin[] =
{
	{.builtin_name="echo", .foo=cell_echo},
	{.builtin_name="env", .foo=cell_env},
	{.builtin_name="exit", .foo=cell_exit},
	{.builtin_name= NULL},
};

void cell_launch(char **args) {
	int wstatus;

	if (Fork() == SHORE) {
		Execvp(args[0], args);
	}

	// parent: wait for the child and record its exit status
	Wait(&wstatus);
	if (WIFEXITED(wstatus)) {
		status = WEXITSTATUS(wstatus);
	} else if (WIFSIGNALED(wstatus)) {
		status = 128 + WTERMSIG(wstatus);
	}
}

int cell_echo(char **args) {
	int i;
	int newline;

	i = 1;
	newline = 1;
	if (args[1] && !strcmp(args[1], "-n")) {
		newline = 0;
		i++;
	}
	for (; args[i]; i++) {
		printf("%s", args[i]);
		if (args[i + 1]) {
			printf(" ");
		}
	}
	if (newline) {
		printf("\n");
	}
	return 0;
}

// exit code defaults to last command's status
int cell_exit(char **args) {
	int code;

	code = args[1] ? atoi(args[1]) : status;
	exit(code);
}

int cell_env(char **args) {
	// extern means that this var exists but not defined here, defined elsewhere
	extern char **environ;

	(void)args;
	if (!environ) {
		return (1);
	}
	for (int i = 0 ; environ[i]; i++) {
		printf("%s\n", environ[i]);
	}
	return 0;
}

void printBanner(void) {

	printf(" ____  _\n"
	       "/ ___|| |__   ___  _ __ ___\n"
	       "\\___ \\| '_ \\ / _ \\| '__/ _ \\\n"
	       " ___) | | | | (_) | | |  __/\n"
	       "|____/|_| |_|\\___/|_|  \\___|\n\n");

}


void Getcwd(char *buf, size_t size) {
	if(NULL == getcwd(buf, size)) {
		perror("getcwd failed!");
		buf[0] = '\0';
	}
}

void *Malloc(size_t size) {

	void *ptr;

	if (size == 0) {
		return(NULL);
	}
	ptr = malloc(size);
	if(!ptr) {
		perror("Malloc Failed!");
		exit(EXIT_FAILURE);
	}
	return (ptr);
}

void *Realloc(void *ptr, size_t size) {
	void *new_ptr;

	new_ptr = realloc(ptr, size);

	if (!new_ptr && size != 0) {
		perror("Realloc Failed");
		exit(EXIT_FAILURE);
	}
	return (new_ptr);

}

void Execvp(const char *file, char *const argv[]) {
	if (!file || !argv) {
		fprintf(stderr, "Execvp: invalid args\n");
		exit(EXIT_FAILURE);
	}

	if (execvp(file, argv) == -1) {
		perror("Shore has failed");
		exit(EX_UNAVAILABLE);
	}
}


pid_t Fork(void) {
	pid_t pid;

	pid = fork();
	if (pid < 0) {
		perror("Fork failed");
		exit(EX_OSERR);
	}
	return (pid);
}

pid_t Wait(int *wstatus) {
	pid_t pid;

	pid = wait(wstatus);
	if (pid == -1) {
		perror("Wait failed");
		exit(EX_OSERR);
	}
	return (pid);
}

char *cell_read_line(void) {
	char *buf;
	size_t bufsize;
	char cwd[BUFSIZ];

	buf = NULL;
	bufsize = 0;

	Getcwd(cwd, sizeof(cwd));
	printf("%s $> ", cwd);
	fflush(stdout);

	if (getline(&buf, &bufsize, stdin) == -1) {
		free(buf);
		buf = NULL;
		if(feof(stdin)) {
			printf("[EOF]\n");
		} else {
			perror("Getline op failed");
		}
	}

	return buf;

}

// argument vector
// ls -la file
// tokens -> ls
// 	-> la
// 	-> file
char **cell_split_line(char *line) {

	// argument vector
	char **tokens;
	size_t bufsize;
	size_t position;

	bufsize = BUFSIZ;
	tokens = Malloc(bufsize * sizeof *tokens);
	position = 0;

	for (char *token = strtok(line, DEL); token; token = strtok(NULL, DEL)) {
		tokens[position++] = token;
		if (position >= bufsize) {
			bufsize *= 2;
			tokens = Realloc(tokens, bufsize * sizeof(*tokens));
		}
	}

	tokens[position] = NULL;
	return tokens;
}

// Is it a builtin?
// call it
// 	echo
// 	env
// 	exit
//
// else -> fork + execvp + wait
void cell_exec(char **args) {
	int i;
	const char *curr;

	// empty line, nothing to do
	if (!args[0]) {
		return;
	}

	i = 0;
	while ((curr = g_builtin[i].builtin_name)) {
		if (!strcmp(curr, args[0])) {
			status = g_builtin[i].foo(args);
			return;
		}
		++i;
	}

	cell_launch(args);

}

int main(void) {

    char *line;
    char **args;
    printBanner();

    // Read -> Eval -> Print -> Loop
    // 1) prompt and get line op
    while((line = cell_read_line())) {

	// 2) Tokens
	args = cell_split_line(line);

	// 3) Print/Execute
	cell_exec(args);

	// 4) free
	free(line);
	free(args);
    }

    return status;
}
