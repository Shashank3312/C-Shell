#ifndef LOG_H
#define LOG_H

#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <unistd.h>
#include <fcntl.h>
#include "display.h"

void store(char input[MAX_INPUT_LENGTH]);
void print(void);
void clear(void);
void execute_c(int cno);

#endif
