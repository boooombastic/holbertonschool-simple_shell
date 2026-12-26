#include "shell.h"

/**
 * execute_command - Forks a process and executes a command
 * @line: Command line input string
 * @prog_name: Name of the shell program (argv[0])
 *
 * Return: Exit status of the executed command
 */
int execute_command(char *line, char *prog_name)
{
	pid_t pid;
	int status;
	char *argv[2];

	argv[0] = line;
	argv[1] = NULL;

	pid = fork();
	if (pid == -1)
	{
		perror(prog_name);
		return (1);
	}

	if (pid == 0)
	{
		if (execve(argv[0], argv, environ) == -1)
		{
			perror(prog_name);
			exit(127);
		}
	}
	else
	{
		waitpid(pid, &status, 0);
		if (WIFEXITED(status))
			return (WEXITSTATUS(status));
	}

	return (0);
}
