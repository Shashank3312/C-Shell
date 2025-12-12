#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <unistd.h>
#include <fcntl.h>
#include <sys/types.h>
#include <sys/wait.h>
#include "io.h"
extern char *fore;
#define COLOR_RESET "\033[0m"
#define COLOR_RED   "\033[31m"

static void trim_whitespace(char *str)
{
    while (*str == ' ' || *str == '\t') str++;
    char *end = str + strlen(str) - 1;
    while (end > str && (*end == ' ' || *end == '\t')) { *end = '\0'; end--; }
}

/* Execute two commands joined by a single pipe */
void execute_pipeline(char *input)
{
    if (fore) strcpy(fore, input);

    char *pipe_pos = strchr(input, '|');
    if (pipe_pos == NULL) {
        execute_com(input);
        return;
    }

    *pipe_pos = '\0';
    char *left  = input;
    char *right = pipe_pos + 1;
    trim_whitespace(left);
    trim_whitespace(right);

    int pipefd[2];
    if (pipe(pipefd) == -1) { perror("pipe"); return; }

    pid_t pid1 = fork();
    if (pid1 == 0) {
        dup2(pipefd[1], STDOUT_FILENO);
        close(pipefd[0]); close(pipefd[1]);
        execute_com(left);
        exit(EXIT_SUCCESS);
    }
    int status;
    waitpid(pid1, &status, 0);
    close(pipefd[1]);

    pid_t pid2 = fork();
    if (pid2 == 0) {
        dup2(pipefd[0], STDIN_FILENO);
        close(pipefd[0]);
        execute_com(right);
        exit(EXIT_SUCCESS);
    }
    close(pipefd[0]);
    waitpid(pid2, &status, 0);
}
