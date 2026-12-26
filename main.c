#include "shell.h"

/**
 * trim_spaces - Trims leading and trailing whitespace from a string
 * @str: Input string
 *
 * Return: Pointer to the trimmed string
 */
char *trim_spaces(char *str)
{
	size_t len;

	while (*str == ' ' || *str == '\t' || *str == '\r')
		str++;

	len = strlen(str);
	while (len > 0 && (str[len - 1] == ' ' ||
		str[len - 1] == '\t' || str[len - 1] == '\r'))
	{
		str[len - 1] = '\0';
		len--;
	}

	return (str);
}

/**
 * print_env - Prints the current environment variables
 */
static void print_env(void)
{
	int i = 0;

	if (!environ)
		return;

	while (environ[i])
	{
		write(STDOUT_FILENO, environ[i], strlen(environ[i]));
		write(STDOUT_FILENO, "\n", 1);
		i++;
	}
}

/**
 * main - Entry point for simple shell 1.0
 * @argc: Argument count
 * @argv: Argument vector
 *
 * Return: 0 on success, or last exit status
 */
int main(int argc, char **argv)
{
	char *line = NULL, *cmd;
	size_t len = 0;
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
		cmd = trim_spaces(line);
		if (*cmd == '\0')
			continue;
		if (strcmp(cmd, "exit") == 0)
			break;
		if (strcmp(cmd, "env") == 0)
		{
			print_env();
			status = 0;
			continue;
		}
		status = execute_command(cmd, argv[0]);
	}
	free(line);
	return (status);
}
