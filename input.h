#ifndef INPUT_H
#define INPUT_H

#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <unistd.h>
#include <ctype.h>
#include "display.h"

#define MAX_ARGS 128

void execute(char input[MAX_INPUT_LENGTH]);
void execute_command(char *argv[], int i);
char *trimspace(char *str);

#endif
