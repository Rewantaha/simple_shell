#include "shell.h"

/* the environment of this shell, a NULL terminated array of "NAME=value" */
static char **env_list;

/**
 * env_count - counts the entries of the environment
 *
 * Return: number of entries
 */
static int env_count(void)
{
	int count = 0;

	while (env_list && env_list[count])
		count++;
	return (count);
}

/**
 * env_init - copies the environment inherited from the parent process
 */
void env_init(void)
{
	int i, count = 0;

	while (environ[count])
		count++;
	env_list = malloc(sizeof(char *) * (count + 1));
	if (!env_list)
		exit(1);
	for (i = 0; i < count; i++)
		env_list[i] = str_dup(environ[i]);
	env_list[count] = NULL;
}

/**
 * env_get - looks up a variable
 * @name: the variable name
 *
 * Return: its value, or NULL when it is not set
 */
char *env_get(const char *name)
{
	int i, len;

	if (!name)
		return (NULL);
	len = str_len(name);
	for (i = 0; env_list && env_list[i]; i++)
	{
		if (strncmp(env_list[i], name, len) == 0 &&
		    env_list[i][len] == '=')
			return (env_list[i] + len + 1);
	}
	return (NULL);
}

/**
 * env_set - sets a variable, adding it when it is missing
 * @name: the variable name
 * @value: the new value
 * @overwrite: when 0, an existing variable keeps its value
 *
 * Return: 0 on success, -1 on failure
 */
int env_set(const char *name, const char *value, int overwrite)
{
	char *entry;
	int i, len, count;

	if (!name || !value || name[0] == '\0' || strchr(name, '='))
		return (-1);
	len = str_len(name);
	entry = malloc(len + str_len(value) + 2);
	if (!entry)
		return (-1);
	sprintf(entry, "%s=%s", name, value);
	for (i = 0; env_list && env_list[i]; i++)
	{
		if (strncmp(env_list[i], name, len) == 0 &&
		    env_list[i][len] == '=')
		{
			if (overwrite)
			{
				free(env_list[i]);
				env_list[i] = entry;
			}
			else
				free(entry);
			return (0);
		}
	}
	count = env_count();
	env_list = realloc(env_list, sizeof(char *) * (count + 2));
	if (!env_list)
		return (-1);
	env_list[count] = entry;
	env_list[count + 1] = NULL;
	return (0);
}

/**
 * env_unset - removes a variable
 * @name: the variable name
 *
 * Return: 0 on success, -1 when the variable is not set
 */
int env_unset(const char *name)
{
	int i, j, len;

	if (!name)
		return (-1);
	len = str_len(name);
	for (i = 0; env_list && env_list[i]; i++)
	{
		if (strncmp(env_list[i], name, len) == 0 &&
		    env_list[i][len] == '=')
		{
			free(env_list[i]);
			for (j = i; env_list[j]; j++)
				env_list[j] = env_list[j + 1];
			return (0);
		}
	}
	return (-1);
}

/**
 * env_all - gives the whole environment
 *
 * Return: the NULL terminated array of entries
 */
char **env_all(void)
{
	return (env_list);
}

/**
 * env_print - prints the environment, one entry per line
 */
void env_print(void)
{
	int i;

	for (i = 0; env_list && env_list[i]; i++)
		printf("%s\n", env_list[i]);
	fflush(stdout);
}
