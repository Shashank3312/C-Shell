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

void reveal(const char *path, int hidden, int longfmt)
{
    DIR *dir = opendir(path);
    if (!dir) {
        perror(COLOR_RED "reveal: cannot open directory" COLOR_RESET);
        return;
    }
    struct dirent *entry;
    while ((entry = readdir(dir)) != NULL) {
        if (!hidden && entry->d_name[0] == '.') continue;
        if (longfmt) {
            char fullpath[4096];
            snprintf(fullpath, sizeof(fullpath), "%s/%s", path, entry->d_name);
            struct stat st;
            if (stat(fullpath, &st) == 0) {
                print_permissions(st.st_mode);
                printf(" %ld", (long)st.st_nlink);
                struct passwd *pw = getpwuid(st.st_uid);
                struct group  *gr = getgrgid(st.st_gid);
                printf(" %s %s", pw ? pw->pw_name : "?", gr ? gr->gr_name : "?");
                printf(" %5lld", (long long)st.st_size);
                char timebuf[64];
                strftime(timebuf, sizeof(timebuf), " %b %d %H:%M", localtime(&st.st_mtime));
                printf("%s", timebuf);
            }
            printf(" ");
        }
        if (S_ISDIR(entry->d_type == DT_DIR ? S_IFDIR : 0))
            printf(COLOR_BLUE "%s\n" COLOR_RESET, entry->d_name);
        else
            printf("%s\n", entry->d_name);
    }
    closedir(dir);
}
