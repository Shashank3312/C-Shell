#include "seek.h"
#define COLOR_RESET "\033[0m"
#define COLOR_RED   "\033[31m"
#define COLOR_BLUE  "\033[34m"
#define COLOR_GREEN "\033[32m"

static void seek_recursive(const char *base, const char *name,
                            int dirs, int files, int effective, int *found)
{
    DIR *dir = opendir(base);
    if (!dir) return;

    struct dirent *entry;
    while ((entry = readdir(dir)) != NULL) {
        if (strcmp(entry->d_name, ".") == 0 || strcmp(entry->d_name, "..") == 0) continue;

        char fullpath[4096];
        snprintf(fullpath, sizeof(fullpath), "%s/%s", base, entry->d_name);

        struct stat st;
        if (stat(fullpath, &st) == -1) continue;

        int is_dir  = S_ISDIR(st.st_mode);
        int is_file = !is_dir;
        int match   = (strcmp(entry->d_name, name) == 0);

        if (dirs  && !is_dir)  goto recurse;
        if (files && !is_file) goto recurse;

        if (match) {
            (*found)++;
            if (is_dir) printf(COLOR_BLUE  "%s\n" COLOR_RESET, fullpath);
            else        printf(COLOR_GREEN "%s\n" COLOR_RESET, fullpath);

            if (effective && *found == 1) {
                if (is_file && (st.st_mode & S_IXUSR)) {
                    char *args[] = { fullpath, NULL };
                    execvp(fullpath, args);
                } else if (is_dir) {
                    chdir(fullpath);
                }
            }
        }

recurse:
        if (is_dir) seek_recursive(fullpath, name, dirs, files, effective, found);
    }
    closedir(dir);
}

void seekl(int dirs, int files, int effective, char *path, char *search)
{
    int found = 0;
    seek_recursive(path, search, dirs, files, effective, &found);
    if (found == 0)
        printf(COLOR_RED "No match found for '%s'\n" COLOR_RESET, search);
}
