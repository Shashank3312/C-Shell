#ifndef ALIASES_H
#define ALIASES_H

#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#define MAX_ALIASES        64
#define MAX_ALIAS_LENGTH   64
#define MAX_COMMAND_LENGTH 512

typedef struct {
    char alias[MAX_ALIAS_LENGTH];
    char command[MAX_COMMAND_LENGTH];
} Alias;

void add_alias(const char *alias, const char *command);
char *find_alias_command(const char *alias);
void parse_myshrc(void);
char *aliase(char *command);

#endif
