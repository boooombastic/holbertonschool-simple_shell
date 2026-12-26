#include "shell.h"

/**
 * main - Entry point for simple shell 0.1
 * @argc: Argument count
 * @argv: Argument vector
 *
 * Return: 0 on success, or last exit status
 */
int main(int argc, char **argv)
{
	char *line = NULL, *cmd;
	size_t len = 0, clen;
	ssize_t nread;
	int status = 0;

	(void)argc;

	while (1)
	{
		if (isatty(STDIN_FILENO))
			write(STDOUT_FILENO, "#cisfun$ ", 9);

		nread = getline(&line, &len, stdin);
		if (nread == -1)
		{
			if (isatty(STDIN_FILENO))
				write(STDOUT_FILENO, "\n", 1);
			break;
		}

		if (nread > 0 && line[nread - 1] == '\n')
			line[nread - 1] = '\0';

		cmd = line;
		while (*cmd == ' ' || *cmd == '\t' || *cmd == '\r')
			cmd++;

		clen = strlen(cmd);
		while (clen > 0 && (cmd[clen - 1] == ' ' ||
			cmd[clen - 1] == '\t' || cmd[clen - 1] == '\r'))
		{
			cmd[clen - 1] = '\0';
			clen--;
		}

		if (*cmd == '\0')
			continue;

		status = execute_command(cmd, argv[0]);
	}

	free(line);
	return (status);
}
