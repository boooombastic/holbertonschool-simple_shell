#include "shell.h"

/**
 * get_path_env - Retrieves the value of PATH from environ
 *
 * Return: Pointer to PATH value, or NULL if not found
 */
static char *get_path_env(void)
{
	int i = 0;

	if (!environ)
		return (NULL);

	while (environ[i])
	{
		if (strncmp(environ[i], "PATH=", 5) == 0)
			return (environ[i] + 5);
		i++;
	}
	return (NULL);
}

/**
 * build_full_path - Concatenates directory and command name
 * @dir: Directory path
 * @cmd: Command name
 *
 * Return: Newly allocated full path string, or NULL on failure
 */
static char *build_full_path(char *dir, char *cmd)
{
	char *full;
	size_t len;

	len = strlen(dir) + strlen(cmd) + 2;
	full = malloc(len);
	if (!full)
		return (NULL);

	strcpy(full, dir);
	strcat(full, "/");
	strcat(full, cmd);
	return (full);
}

/**
 * find_in_path - Resolves a command to an executable path
 * @cmd: Command name or path
 *
 * Return: Allocated executable path if found, or NULL otherwise
 */
char *find_in_path(char *cmd)
{
	char *path_env, *path_copy, *dir, *full;
	struct stat st;

	if (strchr(cmd, '/'))
	{
		if (stat(cmd, &st) == 0 && access(cmd, X_OK) == 0)
			return (strdup(cmd));
		return (NULL);
	}

	path_env = get_path_env();
	if (!path_env || *path_env == '\0')
		return (NULL);

	path_copy = strdup(path_env);
	if (!path_copy)
		return (NULL);

	dir = strtok(path_copy, ":");
	while (dir)
	{
		full = build_full_path(dir, cmd);
		if (full && stat(full, &st) == 0 && access(full, X_OK) == 0)
		{
			free(path_copy);
			return (full);
		}
		free(full);
		dir = strtok(NULL, ":");
	}
	free(path_copy);
	return (NULL);
}
