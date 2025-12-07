#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <unistd.h>
#include <sys/types.h>
#include <sys/wait.h>
#include <ctype.h>
#include "display.h"
#include "input.h"
#include "hop.h"

#define COLOR_RESET "\033[0m"
#define COLOR_RED   "\033[31m"

extern int c;
extern char b_dir[MAX_PATH_LENGTH];
extern char prev_path[MAX_PATH_LENGTH];
char late[MAX_PATH_LENGTH] = "";

char *trimspace(char *str)
{
    char *end;
    while (isspace((char)*str)) str++;
    if (*str == 0) return str;
    end = str + strlen(str) - 1;
    while (end > str && isspace((char)*end)) end--;
    *(end + 1) = '\0';
    return str;
}

void execute_command(char *argv[], int i)
{
    if (i == 0) {
        printf(COLOR_RED "please enter a valid command\n" COLOR_RESET);
        return;
    }

    if (strcmp(argv[0], "hop") == 0) {
        if (i == 1) hop_to_directory(b_dir, prev_path, b_dir);
        else {
            for (int j = 1; j < i; j++)
                hop_to_directory(argv[j], prev_path, b_dir);
        }
    } else if (strcmp(argv[0], "exit") == 0) {
        exit(0);
    } else {
        pid_t pid = fork();
        if (pid == 0) {
            execvp(argv[0], argv);
            /* execvp only returns on error */
            fprintf(stderr, COLOR_RED "command not found: %s\n" COLOR_RESET, argv[0]);
            exit(EXIT_FAILURE);
        } else if (pid > 0) {
            int status;
            waitpid(pid, &status, WUNTRACED);
            if (WIFEXITED(status) && WEXITSTATUS(status) != 0) {
                /* child already printed error */
            }
        } else {
            perror(COLOR_RED "fork failed" COLOR_RESET);
            exit(EXIT_FAILURE);
        }
    }
}

void execute(char input[MAX_INPUT_LENGTH])
{
    char *argv[maxcommandlength];
    int argc = 0;
    char *token = strtok(input, " \t\n");
    while (token != NULL && argc < maxcommandlength - 1) {
        argv[argc++] = token;
        token = strtok(NULL, " \t\n");
    }
    argv[argc] = NULL;
    execute_command(argv, argc);
}
