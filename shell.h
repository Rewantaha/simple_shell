#ifndef SHELL_H
#define SHELL_H

#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <unistd.h>
#include <signal.h>
#include <errno.h>
#include <sys/types.h>
#include <sys/wait.h>

extern char **environ;

/* the name the shell was started with, used in error messages */
extern const char *prog_name;

/* how many lines have been read, used in error messages */
extern unsigned int line_count;

/* status of the last command, used by exit without an argument */
extern int last_status;

/* utils.c */
int str_len(const char *s);
int str_cmp(const char *a, const char *b);
char *str_dup(const char *s);
void print_error(const char *command, const char *message,
		 const char *detail);

/* tokenize.c */
int is_blank(const char *line);
char **split_line(char *line);
void free_tokens(char **tokens);

/* env.c */
void env_init(void);
char *env_get(const char *name);
int env_set(const char *name, const char *value, int overwrite);
int env_unset(const char *name);
char **env_all(void);
void env_print(void);

/* path.c */
char *find_command(const char *command);

/* builtins.c */
int run_builtin(char **argv, int *status);

/* execute.c */
int run_command(char **argv, int *status);

#endif /* SHELL_H */
