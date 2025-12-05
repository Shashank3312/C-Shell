#include "proclore.h"
#define COLOR_RESET "\033[0m"
#define COLOR_RED   "\033[31m"

void proclore(int pid)
{
    char path[1024], line[1024];
    FILE *f;

    printf("pid            : %d\n", pid);

    /* Process state */
    snprintf(path, sizeof(path), "/proc/%d/status", pid);
    f = fopen(path, "r");
    if (!f) { perror(COLOR_RED "proclore: cannot open /proc" COLOR_RESET); return; }
    while (fgets(line, sizeof(line), f))
        if (strncmp(line, "State:", 6) == 0) { printf("Process Status : %s", line + 7); break; }
    fclose(f);

    /* Process group */
    printf("Process Group  : %d\n", getpgid(pid));

    /* Virtual memory */
    snprintf(path, sizeof(path), "/proc/%d/statm", pid);
    f = fopen(path, "r");
    if (f) {
        long vm;
        fscanf(f, "%ld", &vm);
        printf("Virtual Memory : %ld\n", vm);
        fclose(f);
    }

    /* Executable path */
    snprintf(path, sizeof(path), "/proc/%d/exe", pid);
    char exe[1024];
    ssize_t len = readlink(path, exe, sizeof(exe) - 1);
    if (len > 0) { exe[len] = '\0'; printf("Executable Path: %s\n", exe); }
}
