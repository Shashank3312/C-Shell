#include "processes.h"
#define COLOR_RESET "\033[0m"
#define COLOR_RED   "\033[31m"

extern BgProcess bg_processes[MAX_BG_PROCS];
extern int bg_count;
extern int foreground_pgid;

void fg(int job_num)
{
    if (job_num < 1 || job_num > bg_count) {
        printf(COLOR_RED "fg: no such job: %d\n" COLOR_RESET, job_num);
        return;
    }
    BgProcess *job = &bg_processes[job_num - 1];
    foreground_pgid = job->pid;

    tcsetpgrp(STDIN_FILENO, job->pid);
    kill(job->pid, SIGCONT);

    int status;
    waitpid(job->pid, &status, WUNTRACED);
    tcsetpgrp(STDIN_FILENO, getpgrp());

    for (int j = job_num - 1; j < bg_count - 1; j++)
        bg_processes[j] = bg_processes[j + 1];
    bg_count--;
    foreground_pgid = -1;
}

void bg(int job_num)
{
    if (job_num < 1 || job_num > bg_count) {
        printf(COLOR_RED "bg: no such job: %d\n" COLOR_RESET, job_num);
        return;
    }
    BgProcess *job = &bg_processes[job_num - 1];
    kill(job->pid, SIGCONT);
    update_p(job->pid, running);
    printf("[%d] %s resumed in background\n", job_num, job->command);
}
