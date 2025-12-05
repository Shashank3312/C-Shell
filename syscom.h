#ifndef SYSCOM_H
#define SYSCOM_H

#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <unistd.h>
#include <sys/types.h>
#include <sys/wait.h>
#include <signal.h>
#include <ctype.h>
#include "display.h"

#define MAX_BG_PROCS 64
#define MAX_ARGS     128

typedef struct {
    pid_t pid;
    char  command[1024];
} BgProcess;

extern BgProcess bg_processes[MAX_BG_PROCS];
extern int bg_count;

void syscom(char *input);
void kill_all_bg_processes(void);

#endif
