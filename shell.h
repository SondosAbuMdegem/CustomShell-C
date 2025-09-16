//shell.h
#ifndef SHELL_H
#define SHELL_H

char **parse(char *cmdLine);
void execute_command(char **args);
int handle_builtin(char **args);

#endif