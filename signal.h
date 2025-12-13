#ifndef SIGNAL_H
#define SIGNAL_H

#include <stdio.h>
#include <signal.h>
#include <errno.h>
#include <unistd.h>

void send_signal(int pid, int signal_number);
void send_sig(int pid, int signal_number);

#endif
