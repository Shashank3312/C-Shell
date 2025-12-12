#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <unistd.h>
#include <fcntl.h>
#include <sys/wait.h>
#include "io.h"
#define COLOR_RESET "\033[0m"
#define COLOR_RED   "\033[31m"

extern void execute_command(char *[], int);

/* Execute a single command with optional < / > / >> redirection */
void execute_com(char *cmd)
{
    char *argv[maxcommandlength];
    char *token      = strtok(cmd, " \t");
    char *input_file  = NULL;
    char *output_file = NULL;
    int   append      = 0;
    int   i           = 0;

    int stdin_backup  = dup(STDIN_FILENO);
    int stdout_backup = dup(STDOUT_FILENO);

    while (token != NULL) {
        if (strcmp(token, ">") == 0) {
            output_file = strtok(NULL, " "); append = 0;
        } else if (strcmp(token, ">>") == 0) {
            output_file = strtok(NULL, " "); append = 1;
        } else if (strcmp(token, "<") == 0) {
            input_file = strtok(NULL, " ");
        } else {
            argv[i++] = token;
        }
        token = strtok(NULL, " \t");
    }
    argv[i] = NULL;

    if (input_file) {
        int fd_in = open(input_file, O_RDONLY);
        if (fd_in == -1) {
            perror("No such input file found!");
            goto restore;
        }
        dup2(fd_in, STDIN_FILENO);
        close(fd_in);
    }
    if (output_file) {
        int flags = O_WRONLY | O_CREAT | (append ? O_APPEND : O_TRUNC);
        int fd_out = open(output_file, flags, 0644);
        if (fd_out == -1) {
            perror(COLOR_RED "Error opening output file" COLOR_RESET);
            goto restore;
        }
        dup2(fd_out, STDOUT_FILENO);
        close(fd_out);
    }

    execute_command(argv, i);

restore:
    dup2(stdin_backup,  STDIN_FILENO);
    dup2(stdout_backup, STDOUT_FILENO);
    close(stdin_backup);
    close(stdout_backup);
    fflush(stdout);
}
