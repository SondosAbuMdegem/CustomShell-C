//tree.c
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <dirent.h>
#include <sys/stat.h>
#include <unistd.h>

void print_tree(const char *path, int level) {
    DIR *dir = opendir(path);
    if (!dir) return;

    struct dirent *entry;
    while ((entry = readdir(dir)) != NULL) {
        if (strcmp(entry->d_name, ".") == 0 || strcmp(entry->d_name, "..") == 0) continue;

        for (int i = 0; i < level; i++) {
            printf("  ");
        }
        printf("|-- %s\n", entry->d_name);

        char subpath[1024];
        snprintf(subpath, sizeof(subpath), "%s/%s", path, entry->d_name);

        struct stat st;
        stat(subpath, &st);
        if (S_ISDIR(st.st_mode)) {
            print_tree(subpath, level + 1);
        }
    }
    closedir(dir);
}

int main(int argc, char *argv[]) {
    const char *path = argc > 1 ? argv[1] : ".";
    print_tree(path, 0);
    return 0;
}