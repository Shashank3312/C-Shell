#ifndef IMAN_H
#define IMAN_H

#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <unistd.h>
#include <sys/types.h>
#include <sys/socket.h>
#include <netdb.h>
#include <netinet/in.h>
#include <regex.h>

#define BUFFER_SIZE     4096
#define MAX_REQUEST_LEN  512

void iman(char *command_name);

#endif
