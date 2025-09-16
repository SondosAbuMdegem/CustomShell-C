#include <stdio.h>
#include <stdlib.h>
#include <unistd.h>
#include <string.h>
#include <sys/types.h>
#include <fcntl.h>
#include <sys/stat.h>
#include <sys/wait.h>
#include "shell.h"

#define MAX_ARGS 64

void execute_command(char **args) {
    execvp(args[0], args);
    perror("execvp");
}

char **parse(char *cmdLine) {
    char **args = malloc(MAX_ARGS * sizeof(char *));
    char *token;
    int i = 0;

    token = strtok(cmdLine, " ");
    while (token != NULL && i < MAX_ARGS - 1) {
        args[i++] = token;
        token = strtok(NULL, " ");
    }
    args[i] = NULL;
    return args;
}


void handle_pipe(char **args) {
    int pipe_fd[2];
    pid_t pid1, pid2;

    int i = 0;
    while (args[i] != NULL) {
        if (strcmp(args[i], "|") == 0) {
            args[i] = NULL;
            break;
        }
        i++;
    }

    if (pipe(pipe_fd) == -1) {
        perror("pipe");
        return;
    }

    pid1 = fork();
    if (pid1 == 0) { 
        close(pipe_fd[0]);  
        dup2(pipe_fd[1], STDOUT_FILENO);  
        execvp(args[0], args);
        perror("execvp");
        exit(1);
    }

    pid2 = fork();
    if (pid2 == 0) { 
        close(pipe_fd[1]);  
        dup2(pipe_fd[0], STDIN_FILENO);  
        execvp(args[i + 1], &args[i + 1]);
        perror("execvp");
        exit(1);
    }

    close(pipe_fd[0]);
    close(pipe_fd[1]);
    waitpid(pid1, NULL, 0); 
    waitpid(pid2, NULL, 0); 
}

int handle_builtin(char **args) {
    if (strcmp(args[0], "exit") == 0) {
        exit(0);
    } else if (strcmp(args[0], "cd") == 0) {
        if (args[1] == NULL) {
            fprintf(stderr, "cd: missing argument\n");
        } else {
            if (chdir(args[1]) != 0) {
                perror("cd");
            }
        }
        return 1;
    } else if (strcmp(args[0], "pwd") == 0) {
        char cwd[1024];
        if (getcwd(cwd, sizeof(cwd)) != NULL) {
            printf("%s\n", cwd);
        } else {
            perror("pwd");
        }
        return 1;
    } else if (strcmp(args[0], "nano") == 0) {
        if (args[1] == NULL) {
            fprintf(stderr, "nano: missing file argument\n");
        } else {
            char cmd[1024];
            snprintf(cmd, sizeof(cmd), "nano %s", args[1]);
            system(cmd);  
        }
        return 1;
    } else if (strcmp(args[0], "cat") == 0) {
        if (args[1] == NULL) {
            fprintf(stderr, "cat: missing file argument\n");
        } else {
            FILE *file = fopen(args[1], "r");
            if (file == NULL) {
                perror("cat");
            } else {
                char ch;
                while ((ch = fgetc(file)) != EOF) {
                    putchar(ch);  
                }
                fclose(file);
            }
        }
        return 1;
    } else if (strcmp(args[0], "chmod") == 0) {
        if (args[1] == NULL || args[2] == NULL) {
            fprintf(stderr, "chmod: missing arguments\n");
        } else {
            
            char *new_args[] = {"chmod", args[1], args[2], NULL};
            execvp(new_args[0], new_args);
            perror("execvp");
        }
        return 1;
    } else if (strcmp(args[0], "cp") == 0) {
        if (args[1] == NULL || args[2] == NULL) {
            fprintf(stderr, "cp: missing arguments\n");
        } else {
            
            char *new_args[] = {"cp", args[1], args[2], NULL};
            execvp(new_args[0], new_args);
            perror("execvp");
        }
        return 1;
    } else if (strcmp(args[0], "clear") == 0) {
        system("clear");  
        return 1;
    } else if (strcmp(args[0], "grep") == 0) {
        if (args[1] == NULL || args[2] == NULL) {
            fprintf(stderr, "grep: missing arguments\n");
        } else if (strcmp(args[1], "-c") == 0) {
            
            char *new_args[] = {"grep", "-c", args[2], args[3], NULL};
            execvp(new_args[0], new_args);
            perror("execvp");
        } else {
            
            char *new_args[] = {"grep", args[1], args[2], NULL};
            execvp(new_args[0], new_args);
            perror("execvp");
        }
        return 1;
    } else if (strcmp(args[0], "ls") == 0) {
        if (args[1] != NULL && strcmp(args[1], "-l") == 0 && args[2] != NULL && strcmp(args[2], ">") == 0 && args[3] != NULL) {
            
            int fd = open(args[4], O_WRONLY | O_CREAT | O_TRUNC, 0644);
            if (fd == -1) {
                perror("open");
                return 1;
            }
            dup2(fd, STDOUT_FILENO);  
            close(fd);
            execvp("ls", args);  
            perror("execvp");
        } else {
            execvp("ls", args);  
            perror("execvp");
        }
        return 1;
    } else if (strcmp(args[0], "rmdir") == 0) {
        if (args[1] == NULL) {
            fprintf(stderr, "rmdir: missing directory argument\n");
        } else {
            if (rmdir(args[1]) == 0) {
                printf("Directory '%s' removed successfully.\n", args[1]);
            } else {
                perror("rmdir");
            }
        }
        return 1;
    } else if (strchr(args[0], '|')) {
        
        handle_pipe(args);
        return 1;
    }
    return 0;
 
    
}
