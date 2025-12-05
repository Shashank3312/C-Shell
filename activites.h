#ifndef ACTIVITES_H
#define ACTIVITES_H

#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <unistd.h>
#include <sys/types.h>

#define running    0
#define stopped    1
#define terminated 2

void add_p(int pid, char *command, int state);
void update_p(int pid, int state);
void remove_p(int pid);
void print_activities(void);

#endif
