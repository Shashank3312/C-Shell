#ifndef PROCESSES_H
#define PROCESSES_H

#include <stdio.h>
#include <stdlib.h>
#include <unistd.h>
#include <signal.h>
#include <sys/wait.h>
#include <termios.h>
#include "syscom.h"
#include "activites.h"
#include "display.h"

void fg(int job_num);
void bg(int job_num);

#endif
