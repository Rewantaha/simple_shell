#include "shell.h"

/**
 * is_number - tells whether a string is a whole number
 * @s: the string to check
 *
 * Return: 1 when s is an optional sign followed by digits, 0 otherwise
 */
static int is_number(const char *s)
{
	int i = 0;

	if (!s)
		return (0);
	if (s[0] == '-' || s[0] == '+')
		i++;
	if (s[i] == '\0')
		return (0);
	for (; s[i] != '\0'; i++)
	{
		if (s[i] < '0' || s[i] > '9')
			return (0);
	}
	return (1);
}

/**
 * builtin_exit - leaves the shell, optionally with a given status
 * @argv: the command and its arguments
 * @status: receives 2 when the argument is not a number
 */
static void builtin_exit(char **argv, int *status)
{
	if (argv[1] == NULL)
		exit(last_status);
	if (!is_number(argv[1]))
	{
		print_error("exit", "Illegal number:", argv[1]);
		*status = 2;
		return;
	}
	exit((int)strtol(argv[1], NULL, 10));
}

/**
 * builtin_cd - changes the working directory
 * @argv: the command and its arguments
 * @status: receives the exit status
 */
static void builtin_cd(char **argv, int *status)
{
	char cwd[4096];
	char *target = argv[1], *previous;
	int announce = 0;

	previous = str_dup(env_get("PWD"));
	if (target == NULL)
	{
		target = env_get("HOME");
		if (target == NULL)
		{
			print_error("cd", "can't cd to", "HOME");
			*status = 2;
			free(previous);
			return;
		}
	}
	else if (str_cmp(target, "-") == 0)
	{
		target = env_get("OLDPWD");
		if (target == NULL)
			target = previous;
		announce = 1;
	}
	if (target == NULL || chdir(target) != 0)
	{
		print_error("cd", "can't cd to", target ? target : "");
		*status = 2;
		free(previous);
		return;
	}
	if (previous)
		env_set("OLDPWD", previous, 1);
	if (getcwd(cwd, sizeof(cwd)))
		env_set("PWD", cwd, 1);
	if (announce)
		printf("%s\n", cwd);
	fflush(stdout);
	free(previous);
	*status = 0;
}

/**
 * builtin_setenv - adds or changes a variable
 * @argv: the command and its arguments
 * @status: receives the exit status
 */
static void builtin_setenv(char **argv, int *status)
{
	int i = 0;

	if (argv[1] == NULL || argv[2] == NULL)
	{
		print_error("setenv", "usage:", "setenv VARIABLE VALUE");
		*status = 2;
		return;
	}
	if (argv[3] != NULL && is_number(argv[3]))
		i = (int)strtol(argv[3], NULL, 10);
	env_set(argv[1], argv[2], i != 0);
	*status = 0;
}

/**
 * builtin_unsetenv - removes a variable
 * @argv: the command and its arguments
 * @status: receives the exit status
 */
static void builtin_unsetenv(char **argv, int *status)
{
	int i;

	if (argv[1] == NULL)
	{
		print_error("unsetenv", "usage:", "unsetenv VARIABLE");
		*status = 2;
		return;
	}
	for (i = 1; argv[i]; i++)
		env_unset(argv[i]);
	*status = 0;
}

/**
 * builtin_help - prints the commands the shell knows about
 * @status: receives the exit status
 */
static void builtin_help(int *status)
{
	printf("simple_shell, a small UNIX command interpreter\n\n");
	printf("builtins:\n");
	printf("  cd [dir]              change directory, \"cd -\" goes back\n");
	printf("  env                   print the environment\n");
	printf("  setenv NAME VALUE     set a variable\n");
	printf("  unsetenv NAME         remove a variable\n");
	printf("  exit [status]         leave the shell\n");
	printf("  help                  this text\n");
	printf("\nanything else is looked up on PATH and executed\n");
	fflush(stdout);
	*status = 0;
}

/**
 * run_builtin - runs a command when it is a builtin
 * @argv: the command and its arguments
 * @status: receives the exit status
 *
 * Return: 1 when the command was a builtin, 0 when it was not
 */
int run_builtin(char **argv, int *status)
{
	if (str_cmp(argv[0], "exit") == 0)
		builtin_exit(argv, status);
	else if (str_cmp(argv[0], "env") == 0)
	{
		env_print();
		*status = 0;
	}
	else if (str_cmp(argv[0], "setenv") == 0)
		builtin_setenv(argv, status);
	else if (str_cmp(argv[0], "unsetenv") == 0)
		builtin_unsetenv(argv, status);
	else if (str_cmp(argv[0], "cd") == 0)
		builtin_cd(argv, status);
	else if (str_cmp(argv[0], "help") == 0)
		builtin_help(status);
	else
		return (0);
	return (1);
}
