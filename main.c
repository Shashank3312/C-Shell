#include "display.h"
#include "input.h"
#include <signal.h>
#include <unistd.h>

char b_dir[MAX_PATH_LENGTH];
char *fore;
int c = 0;
int fid = -1;
int foreground_pgid = -1;

int main()
{
    char input[MAX_INPUT_LENGTH];
    getcwd(b_dir, sizeof(b_dir));
    fore = (char *)malloc(sizeof(char) * 1024);

    while (1) {
        foreground_pgid = -1;
        display(c);
        c = 0;
        fflush(stdout);

        if (fgets(input, sizeof(input), stdin) == NULL) {
            printf("\n");
            break;
        }
        if (strcmp(input, "\n") == 0) continue;
        execute(input);
    }
    free(fore);
    return 0;
}
