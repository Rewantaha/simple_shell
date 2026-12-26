#include "shell.h"

/**
 * run_command - runs one external command in a child process
 * @argv: the command and its arguments, NULL terminated
 * @status: receives the exit status of the command
 *
 * Return: the exit status, 127 when the command was not found, 126 when it
 * could not be executed
 */
int run_command(char **argv, int *status)
{
	char *path = find_command(argv[0]);
	pid_t pid;
	int wait_status;

	if (!path)
	{
		print_error(argv[0], "not found", NULL);
		*status = 127;
		return (127);
	}
	pid = fork();
	if (pid == 0)
	{
		signal(SIGINT, SIG_DFL);
		execve(path, argv, env_all());
		print_error(argv[0], strerror(errno), NULL);
		_exit(126);
	}
	if (pid < 0)
	{
		print_error(argv[0], strerror(errno), NULL);
		free(path);
		*status = 1;
		return (1);
	}
	free(path);
	if (waitpid(pid, &wait_status, 0) < 0)
	{
		*status = 1;
		return (1);
	}
	if (WIFEXITED(wait_status))
		*status = WEXITSTATUS(wait_status);
	else if (WIFSIGNALED(wait_status))
		*status = 128 + WTERMSIG(wait_status);
	return (*status);
}
