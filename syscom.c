#include "syscom.h"
#include "input.h"
#include <time.h>
#define COLOR_RESET "\033[0m"
#define COLOR_RED   "\033[31m"

extern int foreground_pgid;
extern char late[MAX_PATH_LENGTH];
extern int c;

BgProcess bg_processes[MAX_BG_PROCS];
int bg_count = 0;
int fg_pid   = -1;

char *trimspe(char *str)
{
    char *end;
    while (isspace((char)*str)) str++;
    if (*str == 0) return str;
    end = str + strlen(str) - 1;
    while (end > str && isspace((char)*end)) end--;
    *(end + 1) = '\0';
    return str;
}

void trim_newline(char *str) { str[strcspn(str, "\n")] = '\0'; }

void handle_sigchld(int sig)
{
    /* Use SA_RESTART-safe approach: drain all finished children */
    int saved_errno = errno;
    int status, pid;
    while ((pid = waitpid(-1, &status, WNOHANG | WUNTRACED)) > 0) {
        for (int i = 0; i < bg_count; i++) {
            if (bg_processes[i].pid == pid) {
                if (WIFEXITED(status) || WIFSIGNALED(status)) {
                    if (WIFEXITED(status))
                        printf("\n%s exited normally (%d)\n", bg_processes[i].command, pid);
                    else
                        printf("\n%s exited abnormally (%d)\n", bg_processes[i].command, pid);
                    for (int j = i; j < bg_count - 1; j++)
                        bg_processes[j] = bg_processes[j + 1];
                    bg_count--;
                }
                fflush(stdout);
                break;
            }
        }
    }
    errno = saved_errno;
}

static void run_foreground(char **args, char *command)
{
    int pid = fork();
    fg_pid = pid;
    if (pid == 0) {
        execvp(args[0], args);
        printf(COLOR_RED "command not found: %s\n" COLOR_RESET, args[0]);
        exit(EXIT_FAILURE);
    } else if (pid > 0) {
        foreground_pgid = pid;
        int start = time(NULL);
        int status;
        waitpid(pid, &status, WUNTRACED);
        int elapsed = (int)(time(NULL) - start);
        if (elapsed > 2) c = elapsed;
    } else {
        perror("fork failed");
    }
}

static void run_background(char **args, char *command)
{
    int pid = fork();
    if (pid == 0) {
        setpgid(0, 0); /* own process group — immune to shell Ctrl+C */
        execvp(args[0], args);
        exit(EXIT_SUCCESS);
    } else if (pid > 0) {
        printf("%d\n", pid);
        if (bg_count < MAX_BG_PROCS) {
            bg_processes[bg_count].pid = pid;
            strncpy(bg_processes[bg_count].command, command, 1023);
            bg_count++;
        } else {
            printf(COLOR_RED "Max background processes limit reached.\n" COLOR_RESET);
        }
    } else {
        perror("fork failed");
    }
}

void kill_all_bg_processes()
{
    for (int i = 0; i < bg_count; i++) {
        kill(bg_processes[i].pid, SIGKILL);
        waitpid(bg_processes[i].pid, NULL, 0);
    }
    bg_count = 0;
}

static void command(char *input, int bg)
{
    char copy[4096];
    strncpy(copy, input, 4095); copy[4095] = '\0';
    char *args[MAX_ARGS];
    char *token = strtok(copy, " \t");
    int argc = 0;
    while (token && argc < MAX_ARGS - 1) { args[argc++] = token; token = strtok(NULL, " \t"); }
    args[argc] = NULL;
    if (argc == 0) return;
    if (bg) run_background(args, input);
    else    run_foreground(args, input);
}

void syscom(char *input)
{
    signal(SIGCHLD, handle_sigchld);
    trim_newline(input);
    if (strcmp(input, "exit") == 0) { kill_all_bg_processes(); exit(0); }
    trimspe(input);
    int flag = (input[strlen(input) - 1] != '&');
    char *bg_commands[MAX_ARGS];
    int count = 0;
    char *bg_cmd = strtok(input, "&");
    while (bg_cmd != NULL) {
        bg_commands[count++] = trimspe(bg_cmd);
        bg_cmd = strtok(NULL, "&");
    }
    int last = count - 1;
    if (!flag) last++;
    for (int i = 0; i < last; i++) command(bg_commands[i], 1);
    if (flag) command(bg_commands[last], 0);
}
