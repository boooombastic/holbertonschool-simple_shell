#include "shell.h"

/**
 * split_args - Splits a command line into arguments array
 * @cmd: Command line string (modified in place)
 * @args: Output array of pointers to arguments
 * @max_args: Maximum number of arguments
 *
 * Return: Number of arguments parsed
 */
static int split_args(char *cmd, char **args, int max_args)
{
	int i = 0;
	char *token;

	token = strtok(cmd, " \t\r\n");
	while (token != NULL && i < max_args - 1)
	{
		args[i++] = token;
		token = strtok(NULL, " \t\r\n");
	}
	args[i] = NULL;
	return (i);
}

/**
 * execute_command - Forks and executes a command with arguments
 * @cmd: Full command line string
 * @prog_name: Name of the shell program (argv[0])
 *
 * Return: Exit status of the executed command
 */
int execute_command(char *cmd, char *prog_name)
{
	pid_t pid;
	int status, argc;
	char *args[64];

	argc = split_args(cmd, args, 64);
	if (argc == 0)
		return (0);

	pid = fork();
	if (pid == -1)
	{
		perror(prog_name);
		return (1);
	}
	if (pid == 0)
	{
		if (execve(args[0], args, environ) == -1)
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
