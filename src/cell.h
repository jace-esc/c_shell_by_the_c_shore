#ifndef CELL_H
# define CELL_H
# define DEL "\n\t \v\f\r"
# define SHORE 0

# include <stdio.h>
# include <stdlib.h>
# include <string.h>
# include <unistd.h>
# include <sysexits.h>
# include <sys/types.h>
# include <sys/wait.h>

typedef struct s_builtin {
	const char *builtin_name;
	int (*foo)(char **);
} t_builtin;

// builtins
int		cell_echo(char **args);
int		cell_env(char **args);
int		cell_exit(char **args);

// wrappers
void	Getcwd(char *buf, size_t size);
void	*Malloc(size_t size);
void	*Realloc(void *ptr, size_t size);
void	Execvp(const char *file, char *const argv[]);
pid_t	Fork(void);
pid_t	Wait(int *wstatus);

// shell
void	printBanner(void);
char	*cell_read_line(void);
char	**cell_split_line(char *line);
void	cell_launch(char **args);
void	cell_exec(char **args);

#endif
