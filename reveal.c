#include "reveal.h"
#define COLOR_RESET "\033[0m"
#define COLOR_BLUE  "\033[34m"
#define COLOR_RED   "\033[31m"

static void print_permissions(mode_t mode)
{
    printf((S_ISDIR(mode)) ? "d" : "-");
    printf((mode & S_IRUSR) ? "r" : "-");
    printf((mode & S_IWUSR) ? "w" : "-");
    printf((mode & S_IXUSR) ? "x" : "-");
    printf((mode & S_IRGRP) ? "r" : "-");
    printf((mode & S_IWGRP) ? "w" : "-");
    printf((mode & S_IXGRP) ? "x" : "-");
    printf((mode & S_IROTH) ? "r" : "-");
    printf((mode & S_IWOTH) ? "w" : "-");
    printf((mode & S_IXOTH) ? "x" : "-");
}

static int cmp_entry(const void *a, const void *b)
{
    return strcmp(*(const char **)a, *(const char **)b);
}

void reveal(const char *path, int hidden, int longfmt)
{
    DIR *dir = opendir(path);
    if (!dir) {
        perror(COLOR_RED "reveal: cannot open directory" COLOR_RESET);
        return;
    }

    /* Collect and sort entries before printing */
    char *names[4096];
    int count = 0;
    struct dirent *entry;
    while ((entry = readdir(dir)) != NULL) {
        if (!hidden && entry->d_name[0] == '.') continue;
        names[count++] = strdup(entry->d_name);
    }
    closedir(dir);
    qsort(names, count, sizeof(char *), cmp_entry);

    for (int k = 0; k < count; k++) {
        if (longfmt) {
            char fullpath[4096];
            snprintf(fullpath, sizeof(fullpath), "%s/%s", path, names[k]);
            struct stat st;
            if (stat(fullpath, &st) == 0) {
                print_permissions(st.st_mode);
                struct passwd *pw = getpwuid(st.st_uid);
                struct group  *gr = getgrgid(st.st_gid);
                printf(" %2ld %-8s %-8s %6lld",
                       (long)st.st_nlink,
                       pw ? pw->pw_name : "?",
                       gr ? gr->gr_name : "?",
                       (long long)st.st_size);
                char timebuf[32];
                strftime(timebuf, sizeof(timebuf), " %b %d %H:%M", localtime(&st.st_mtime));
                printf("%s ", timebuf);
                if (S_ISDIR(st.st_mode))
                    printf(COLOR_BLUE "%s\n" COLOR_RESET, names[k]);
                else
                    printf("%s\n", names[k]);
            }
        } else {
            printf("%s\n", names[k]);
        }
        free(names[k]); /* Valgrind: free each strdup'd name */
    }
}
