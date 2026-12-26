#include "shell.h"

/**
 * find_command - looks a command up on PATH
 * @command: the command name, possibly already a path
 *
 * Return: a newly allocated full path to an executable file, or NULL when
 * the command cannot be found
 */
char *find_command(const char *command)
{
	char *path, *copy, *dir, *candidate;
	char *found = NULL;
	int len;

	if (!command || command[0] == '\0')
		return (NULL);
	if (strchr(command, '/') != NULL)
	{
		if (access(command, X_OK) == 0)
			return (str_dup(command));
		return (NULL);
	}
	path = env_get("PATH");
	if (!path)
		path = "/bin:/usr/bin";
	copy = str_dup(path);
	if (!copy)
		return (NULL);
	for (dir = strtok(copy, ":"); dir; dir = strtok(NULL, ":"))
	{
		len = str_len(dir) + str_len(command) + 2;
		candidate = malloc(len);
		if (!candidate)
			break;
		sprintf(candidate, "%s/%s", dir, command);
		if (access(candidate, X_OK) == 0)
		{
			found = candidate;
			break;
		}
		free(candidate);
	}
	free(copy);
	return (found);
}
