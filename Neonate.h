#ifndef NEONATE_H
#define NEONATE_H

#include <stdio.h>
#include <stdlib.h>
#include <termios.h>
#include <sys/select.h>
#include <signal.h>
#include <unistd.h>

extern int stop;

int nenoate(int interval);

#endif
