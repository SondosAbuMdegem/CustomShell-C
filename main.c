//main.c
#include <stdio.h>
#include <stdlib.h>
#include <unistd.h>
#include <string.h>
#include <sys/wait.h>
#include "shell.h"

int main() {
    char *cmdLine = NULL;
    size_t len = 0;
    char **args;
    pid_t pid;

    while (1) {
        printf("shell> ");
        if (getline(&cmdLine, &len, stdin) == -1) {
            perror("getline");
            break;
        }

        cmdLine[strcspn(cmdLine, "\n")] = 0;

        args = parse(cmdLine);
        if (args[0] == NULL) {
            free(args);
            continue;
        }

        if (handle_builtin(args)) {
            free(args);
            continue;
        }

        pid = fork();
        if (pid == 0) {
            execute_command(args);
            exit(1);
        } else if (pid > 0) {
            waitpid(pid, NULL, 0);
        } else {
            perror("fork");
        }

        free(args);
    }

    free(cmdLine);
    return 0;
}