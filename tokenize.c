#include "shell.h"

/**
 * is_blank - tells whether a line holds nothing but spaces and tabs
 * @line: the line to check
 *
 * Return: 1 when blank, 0 otherwise
 */
int is_blank(const char *line)
{
	int i;

	for (i = 0; line[i] != '\0'; i++)
	{
		if (line[i] != ' ' && line[i] != '\t')
			return (0);
	}
	return (1);
}

/**
 * split_line - splits a line into words on spaces and tabs
 * @line: the line, modified in place
 *
 * Return: a NULL terminated array of pointers into line, or NULL when
 * memory runs out
 */
char **split_line(char *line)
{
	char **tokens;
	int count = 0, i = 0;

	tokens = malloc(sizeof(char *) * (str_len(line) / 2 + 2));
	if (!tokens)
		return (NULL);
	while (line[i] != '\0')
	{
		while (line[i] == ' ' || line[i] == '\t')
			i++;
		if (line[i] == '\0')
			break;
		tokens[count++] = line + i;
		while (line[i] != '\0' && line[i] != ' ' && line[i] != '\t')
			i++;
		if (line[i] != '\0')
			line[i++] = '\0';
	}
	tokens[count] = NULL;
	return (tokens);
}

/**
 * free_tokens - frees the array returned by split_line
 * @tokens: the array
 */
void free_tokens(char **tokens)
{
	free(tokens);
}
