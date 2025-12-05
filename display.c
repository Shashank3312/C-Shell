#include "display.h"
#define COLOR_GREEN "\033[32m"
#define COLOR_BLUE  "\033[34m"
#define COLOR_RESET "\033[0m"

extern char b_dir[MAX_PATH_LENGTH];

int hname(char **hname_out)
{
    struct utsname buff;
    if (uname(&buff) == 0) {
        *hname_out = buff.nodename;
        return 1;
    }
    perror("uname");
    return -1;
}

void display(int t)
{
    char *hostname = (char *)malloc(sizeof(char) * 100);
    char cwd[MAX_PATH_LENGTH];
    struct passwd *pw = getpwuid(getuid());
    char *username = pw->pw_name;

    if (hname(&hostname) == -1) {
        perror("name");
        exit(EXIT_FAILURE);
    }
    getcwd(cwd, sizeof(cwd));

    if (strncmp(cwd, b_dir, strlen(b_dir)) == 0) {
        printf(COLOR_GREEN "%s@%s:" COLOR_BLUE "~%s $" COLOR_RESET,
               username, hostname, cwd + strlen(b_dir));
    } else {
        printf(COLOR_GREEN "%s@%s: " COLOR_BLUE "%s $" COLOR_RESET,
               username, hostname, cwd);
    }
    free(hostname);
}
