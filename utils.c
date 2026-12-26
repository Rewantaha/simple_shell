#include "shell.h"

/**
 * str_len - length of a string
 * @s: the string, may be NULL
 *
 * Return: number of characters, 0 for NULL
 */
int str_len(const char *s)
{
	int len = 0;

	if (!s)
		return (0);
	while (s[len] != '\0')
		len++;
	return (len);
}

/**
 * str_cmp - compares two strings
 * @a: first string
 * @b: second string
 *
 * Return: 0 when equal, otherwise the difference of the first
 * differing characters
 */
int str_cmp(const char *a, const char *b)
{
	int i = 0;

	while (a[i] != '\0' && a[i] == b[i])
		i++;
	return ((unsigned char)a[i] - (unsigned char)b[i]);
}

/**
 * str_dup - copies a string into freshly allocated memory
 * @s: the string, may be NULL
 *
 * Return: the copy, or NULL when s is NULL or memory runs out
 */
char *str_dup(const char *s)
{
	char *copy;
	int len, i;

	if (!s)
		return (NULL);
	len = str_len(s);
	copy = malloc(len + 1);
	if (!copy)
		return (NULL);
	for (i = 0; i <= len; i++)
		copy[i] = s[i];
	return (copy);
}

/**
 * print_error - writes an error message to standard error
 * @command: the command the error is about
 * @message: what went wrong
 * @detail: extra text appended to the message, may be NULL
 *
 * The message has the shape "prog: line: command: message detail".
 */
void print_error(const char *command, const char *message,
		 const char *detail)
{
	fprintf(stderr, "%s: %u: %s: %s", prog_name, line_count, command,
		message);
	if (detail)
		fprintf(stderr, " %s", detail);
	fputc('\n', stderr);
	fflush(stderr);
}
