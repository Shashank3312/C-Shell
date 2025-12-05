#ifndef HOP_H
#define HOP_H

#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <unistd.h>
#include <limits.h>
#include "display.h"

extern char prev_path[MAX_PATH_LENGTH];

void hop_to_directory(const char *path, char *prev_path, const char *home_directory);
void print_current_directory(void);

#endif
