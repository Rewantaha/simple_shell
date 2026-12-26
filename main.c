#include "shell.h"

const char *prog_name = "hsh";
unsigned int line_count = 0;
int last_status = 0;

/**
 * run_line - splits and runs one line of input
 * @line: the line, without its newline
 *
 * Return: the exit status of the command
 */
static int run_line(char *line)
{
	char **tokens;
	int status = last_status;

	tokens = split_line(line);
	if (!tokens)
		return (last_status);
	if (tokens[0] != NULL && !run_builtin(tokens, &status))
		run_command(tokens, &status);
	free_tokens(tokens);
	return (status);
}

/**
 * run_stream - reads and runs lines until the stream ends
 * @stream: where the commands come from
 * @interactive: non zero to show a prompt
 *
 * Return: the status of the last command
 */
static int run_stream(FILE *stream, int interactive)
{
	char *line = NULL;
	size_t size = 0;
	ssize_t len;

	for (;;)
	{
		if (interactive)
		{
			fputs("$ ", stdout);
			fflush(stdout);
		}
		len = getline(&line, &size, stream);
		if (len < 0)
		{
			if (interactive)
				fputc('\n', stdout);
			break;
		}
		line_count++;
		if (len > 0 && line[len - 1] == '\n')
			line[len - 1] = '\0';
		if (is_blank(line))
			continue;
		last_status = run_line(line);
	}
	free(line);
	return (last_status);
}

/**
 * main - entry point of the shell
 * @argc: argument count
 * @argv: argument vector
 *
 * With no argument the shell reads standard input. With one argument it
 * reads the commands from that file.
 *
 * Return: the status of the last command
 */
int main(int argc, char **argv)
{
	FILE *stream = stdin;
	int interactive = isatty(STDIN_FILENO);

	prog_name = argv[0];
	if (argc > 1)
	{
		stream = fopen(argv[1], "r");
		if (!stream)
		{
			fprintf(stderr, "%s: 0: Can't open %s\n", argv[0], argv[1]);
			return (127);
		}
		interactive = 0;
	}
	if (interactive)
		signal(SIGINT, SIG_IGN);
	if (stream == stdin)
		setvbuf(stdin, NULL, _IONBF, 0);
	env_init();
	last_status = run_stream(stream, interactive);
	if (stream != stdin)
		fclose(stream);
	return (last_status);
}
