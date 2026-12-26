#ifndef SHELL_H
#define SHELL_H

#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <unistd.h>
#include <sys/types.h>
#include <sys/wait.h>
#include <sys/stat.h>

extern char **environ;

char *trim_spaces(char *str);
char *find_in_path(char *cmd);
int execute_command(char *cmd, char *prog_name);

#endif
